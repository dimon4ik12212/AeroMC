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
#pragma once

#include <QString>

#include "QObjectPtr.h"
#include "tasks/Task.h"

/**
 * Keeps the authlib-injector jar used by Ely.by accounts.
 *
 * The jar is downloaded into the launcher data folder on the first launch of an Ely.by profile and
 * then passed to the game as -javaagent:<jar>=ely.by, which redirects the authentication and the
 * skin lookups to the Ely.by servers.
 */
class AuthlibInjector {
   public:
    AuthlibInjector() = delete;

    /** Absolute path of the jar inside the launcher data folder. */
    static QString jarPath();
    /** Whether the jar has already been downloaded. */
    static bool isDownloaded();
    /** Creates (but does not start) the task downloading the latest release of the jar. */
    static shared_qobject_ptr<Task> createDownloadTask();
};
