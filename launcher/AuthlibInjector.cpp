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

#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QUrl>

#include "Application.h"
#include "FileSystem.h"
#include "net/NetJob.h"
#include "net/Request.h"

namespace {
// AeroMC: authlib-injector is downloaded from the official mirror (the GitHub Releases link does not work).
// The mirror root serves a JSON manifest and the jar is fetched from its "download_url".
// Whenever the manifest cannot be fetched or parsed, the mirror URL itself is used as a direct link.
const char* s_manifestUrl = "https://yushi.moe";
const char* s_fallbackUrl = "https://yushi.moe";
const char* s_jarFileName = "authlib-injector.jar";

// Resolves the real download URL from the mirror manifest, then downloads the jar,
// retrying through the direct mirror link if anything goes wrong.
class AuthlibInjectorDownloadTask : public Task {
   public:
    void executeTask() override
    {
        setStatus(tr("Resolving the authlib-injector download..."));
        auto [request, payload] = Net::Request::makeByteArray(QUrl(QString::fromLatin1(s_manifestUrl)));
        m_request = request;
        m_payload = payload;
        m_request->setNetwork(APPLICATION->network());
        connect(m_request.get(), &Task::succeeded, this, [this] { onManifestFinished(); });
        // a failed manifest fetch simply means we fall back to the direct link
        connect(m_request.get(), &Task::failed, this, [this](const QString&) { onManifestFinished(); });
        m_request->start();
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
    void onManifestFinished()
    {
        if (getState() != State::Running) {
            return;
        }
        QString url;
        QJsonParseError parseError{};
        const QJsonDocument document = QJsonDocument::fromJson(*m_payload, &parseError);
        if (parseError.error == QJsonParseError::NoError && document.isObject()) {
            const QJsonValue value = document.object().value(QStringLiteral("download_url"));
            if (value.isString()) {
                url = value.toString();
            }
        }
        startJarDownload(url.isEmpty() ? QString::fromLatin1(s_fallbackUrl) : url);
    }

    void startJarDownload(const QString& url)
    {
        const QString target = AuthlibInjector::jarPath();
        // download to a temporary file first, a truncated jar must not be mistaken for a complete one
        const QString partial = target + QStringLiteral(".part");

        setStatus(tr("Downloading authlib-injector..."));
        m_job = makeShared<NetJob>("AuthlibInjector", APPLICATION->network());
        propagateFromOther(m_job.get());
        m_job->addNetAction(Net::Request::makeFile(QUrl(url), partial));
        connect(m_job.get(), &Task::succeeded, this, [this, target, partial] {
            QFile::remove(target);
            QFile::rename(partial, target);
            emitSucceeded();
        });
        connect(m_job.get(), &Task::failed, this, [this, url](const QString& reason) {
            if (getState() != State::Running) {
                return;
            }
            if (url != QString::fromLatin1(s_fallbackUrl)) {
                // the resolved URL failed - retry once through the direct mirror link
                startJarDownload(QString::fromLatin1(s_fallbackUrl));
            } else {
                emitFailed(reason);
            }
        });
        m_job->start();
    }

    Net::Request::Ptr m_request;
    NetJob::Ptr m_job;
    QByteArray* m_payload = nullptr;
};
}  // namespace

QString AuthlibInjector::jarPath()
{
    return FS::PathCombine(APPLICATION->dataRoot(), QString::fromLatin1(s_jarFileName));
}

bool AuthlibInjector::isDownloaded()
{
    const QFileInfo info(jarPath());
    return info.exists() && info.size() > 0;
}

shared_qobject_ptr<Task> AuthlibInjector::createDownloadTask()
{
    return makeShared<AuthlibInjectorDownloadTask>();
}
