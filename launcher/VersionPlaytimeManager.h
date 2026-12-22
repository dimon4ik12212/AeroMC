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

#include <QMap>
#include <QObject>
#include <QString>

class BaseInstance;

/**
 * Tracks how long the user played each Minecraft version, independently of instances.
 *
 * Totals are keyed by the "net.minecraft" component version (for example "1.20.1") and stored in
 * version_playtime.json in the launcher data root, so the numbers survive instance deletion.
 */
class VersionPlaytimeManager : public QObject {
    Q_OBJECT

   public:
    explicit VersionPlaytimeManager(QObject* parent = nullptr);

    /** Adds a finished session (in seconds) to the total of the instance's Minecraft version. */
    void recordSession(BaseInstance* instance, qint64 seconds);

    /** Totals per Minecraft version, ordered by version name. */
    QMap<QString, qint64> playTimes() const;
    /** Sum of all versions, in seconds. */
    qint64 totalPlayTime() const;

   private:
    void load() const;
    void save() const;
    QString filePath() const;

    mutable QMap<QString, qint64> m_playTimes;
    mutable bool m_loaded = false;
};
