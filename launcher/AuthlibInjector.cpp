// SPDX-License-Identifier: GPL-3.0-only
/*
 *  AeroMC - custom fork of Prism Launcher
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#include "AuthlibInjector.h"

#include <QCryptographicHash>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QPair>
#include <QStringList>
#include <QTimer>
#include <QUrl>

#include <QDebug>

#include "Application.h"
#include "FileSystem.h"
#include "net/NetJob.h"
#include "net/Request.h"

namespace {
// AeroMC: authlib-injector is downloaded from the official mirror, whose manifest provides the download
// URL and the SHA-256 of the jar. The GitHub releases API and a direct link to the current release are
// the fallbacks. Whatever the source, the downloaded file is validated before it replaces the jar.
const char* s_mirrorManifestUrl = "https://authlib-injector.yushi.moe/artifact/latest.json";
const char* s_githubManifestUrl = "https://api.github.com/repos/yushijinhun/authlib-injector/releases/latest";
const char* s_releaseUrl = "https://github.com/yushijinhun/authlib-injector/releases/download/v1.2.8/authlib-injector-1.2.8.jar";
const char* s_jarFileName = "authlib-injector.jar";

// an HTML error page served instead of a jar is far smaller than the real archive (about 340 KB)
constexpr qint64 s_minJarBytes = 50 * 1024;

// a download candidate: URL + expected SHA-256 (empty when the source does not provide a checksum)
using DownloadCandidate = QPair<QString, QString>;

// AeroMC: accepts a file only when it is big enough, starts with the ZIP local file header
// ("PK\x03\x04") and, when a checksum is known, matches it
bool isValidJarFile(const QString& path, const QString& expectedSha256)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    if (file.size() <= s_minJarBytes) {
        return false;
    }
    if (file.read(4) != QByteArray("PK\3\4", 4)) {
        return false;
    }
    if (!expectedSha256.isEmpty()) {
        file.seek(0);
        const QString actual = QString::fromLatin1(QCryptographicHash::hash(file.readAll(), QCryptographicHash::Sha256).toHex());
        if (actual.compare(expectedSha256, Qt::CaseInsensitive) != 0) {
            return false;
        }
    }
    return true;
}

// Walks the manifest sources, then downloads the jar from every candidate in order.
// The jar always goes to a temporary file first, a truncated or bogus file is never renamed.
class AuthlibInjectorDownloadTask : public Task {
   public:
    void executeTask() override
    {
        m_manifests << QString::fromLatin1(s_mirrorManifestUrl) << QString::fromLatin1(s_githubManifestUrl);
        tryNextManifest();
    }

    bool canAbort() const override { return true; }

    bool abort() override
    {
        // mark ourselves as aborted first, so signals fired by the aborted children are ignored
        if (isRunning()) {
            emitAborted();
        }
        if (m_request != nullptr) {
            m_request->abort();
        }
        if (m_job != nullptr) {
            m_job->abort();
        }
        return true;
    }

   private:
    void tryNextManifest()
    {
        if (getState() != State::Running) {
            return;
        }
        if (m_manifests.isEmpty()) {
            if (m_candidates.isEmpty()) {
                // no manifest worked - still try the direct link to the release as a last resort
                m_candidates.append(DownloadCandidate(QString::fromLatin1(s_releaseUrl), QString()));
            }
            startJarDownload();
            return;
        }

        const QString manifestUrl = m_manifests.takeFirst();
        setStatus(tr("Resolving the authlib-injector download..."));
        auto [request, payload] = Net::Request::makeByteArray(QUrl(manifestUrl));
        m_request = request;
        m_payload = payload;
        m_request->setNetwork(APPLICATION->network());
        m_request->setRedirectPolicy(QNetworkRequest::NoLessSafeRedirectPolicy);
        connect(m_request.get(), &Task::succeeded, this, [this] { onManifestFinished(); });
        // an unusable manifest simply means we move on to the next source
        connect(m_request.get(), &Task::failed, this, [this](const QString& reason) {
            if (getState() != State::Running) {
                return;
            }
            m_lastError = reason;
            // deferred: the finished request must not be destroyed in the middle of its own signal emission
            QTimer::singleShot(0, this, [this] { tryNextManifest(); });
        });
        m_request->start();
    }

    void onManifestFinished()
    {
        if (getState() != State::Running) {
            return;
        }
        QString url;
        QString sha256;
        if (m_payload != nullptr) {
            QJsonParseError parseError{};
            const QJsonDocument document = QJsonDocument::fromJson(*m_payload, &parseError);
            if (parseError.error == QJsonParseError::NoError && document.isObject()) {
                const QJsonObject object = document.object();
                // official mirror: { "download_url": "...", "checksums": { "sha256": "..." } }
                url = object.value(QStringLiteral("download_url")).toString();
                sha256 = object.value(QStringLiteral("checksums")).toObject().value(QStringLiteral("sha256")).toString();
                // GitHub releases API: { "assets": [ { "name": "...jar", "browser_download_url": "..." } ] }
                if (url.isEmpty()) {
                    const QJsonArray assets = object.value(QStringLiteral("assets")).toArray();
                    for (const QJsonValue& asset : assets) {
                        const QJsonObject entry = asset.toObject();
                        if (entry.value(QStringLiteral("name")).toString().endsWith(QStringLiteral(".jar"))) {
                            url = entry.value(QStringLiteral("browser_download_url")).toString();
                            break;
                        }
                    }
                }
            }
        }

        if (url.isEmpty()) {
            // no usable manifest - try the next source
            QTimer::singleShot(0, this, [this] { tryNextManifest(); });
            return;
        }

        m_candidates.append(DownloadCandidate(url, sha256));
        // last resort: a direct link to the current GitHub release (may go stale, the live sources come first)
        m_candidates.append(DownloadCandidate(QString::fromLatin1(s_releaseUrl), QString()));
        startJarDownload();
    }

    void startJarDownload()
    {
        if (getState() != State::Running) {
            return;
        }
        if (m_candidates.isEmpty()) {
            emitFailed(m_lastError.isEmpty() ? tr("Could not download a valid authlib-injector.jar.") : m_lastError);
            return;
        }

        const DownloadCandidate candidate = m_candidates.takeFirst();
        const QString url = candidate.first;
        const QString expectedSha256 = candidate.second;
        const QString target = AuthlibInjector::jarPath();
        const QString partial = target + QStringLiteral(".part");
        QFile::remove(partial);

        setStatus(tr("Downloading authlib-injector..."));
        m_job = makeShared<NetJob>("AuthlibInjector", APPLICATION->network());
        propagateFromOther(m_job.get());
        auto download = Net::Request::makeFile(QUrl(url), partial);
        download->setRedirectPolicy(QNetworkRequest::NoLessSafeRedirectPolicy);
        m_job->addNetAction(download);
        connect(m_job.get(), &Task::succeeded, this, [this, target, partial, url, expectedSha256] {
            if (isValidJarFile(partial, expectedSha256)) {
                QFile::remove(target);
                QFile::rename(partial, target);
                emitSucceeded();
                return;
            }
            qWarning() << "The authlib-injector downloaded from" << url << "failed validation, trying the next source";
            QFile::remove(partial);
            m_lastError = tr("The downloaded authlib-injector.jar is not a valid archive.");
            QTimer::singleShot(0, this, [this] { startJarDownload(); });
        });
        connect(m_job.get(), &Task::failed, this, [this, url](const QString& reason) {
            if (getState() != State::Running) {
                return;
            }
            qWarning() << "Downloading authlib-injector from" << url << "failed:" << reason;
            m_lastError = reason;
            QTimer::singleShot(0, this, [this] { startJarDownload(); });
        });
        m_job->start();
    }

    Net::Request::Ptr m_request;
    NetJob::Ptr m_job;
    QByteArray* m_payload = nullptr;
    QStringList m_manifests;
    QList<DownloadCandidate> m_candidates;
    QString m_lastError;
};
}  // namespace

QString AuthlibInjector::jarPath()
{
    return FS::PathCombine(APPLICATION->dataRoot(), QString::fromLatin1(s_jarFileName));
}

bool AuthlibInjector::isDownloaded()
{
    // AeroMC: only a validated archive counts - a previously downloaded broken file gets replaced
    return isValidJarFile(jarPath(), QString());
}

shared_qobject_ptr<Task> AuthlibInjector::createDownloadTask()
{
    return makeShared<AuthlibInjectorDownloadTask>();
}
