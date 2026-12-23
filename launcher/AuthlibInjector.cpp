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
#include <QUrl>

#include "Application.h"
#include "FileSystem.h"
#include "net/NetJob.h"
#include "net/Request.h"

namespace {
// latest release of the authlib-injector project
// AeroMC: official authlib-injector download from yushijinhun/authlib-injector
const char* s_downloadUrl = "https://github.com/yushijinhun/authlib-injector/releases/latest/download/authlib-injector.jar";
const char* s_jarFileName = "authlib-injector.jar";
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
    const QString target = jarPath();
    // download to a temporary file first, a truncated jar must not be mistaken for a complete one
    const QString partial = target + QStringLiteral(".part");

    auto job = makeShared<NetJob>("AuthlibInjector", APPLICATION->network());
    job->addNetAction(Net::Request::makeFile(QUrl(QString::fromLatin1(s_downloadUrl)), partial));
    QObject::connect(job.get(), &Task::succeeded, job.get(), [target, partial] {
        QFile::remove(target);
        QFile::rename(partial, target);
    });
    return job;
}
