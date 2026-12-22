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

#include <QDialog>

class QLabel;
class QTableWidget;

/**
 * Shows total play time per Minecraft version, read from VersionPlaytimeManager.
 */
class VersionStatsDialog : public QDialog {
    Q_OBJECT

   public:
    explicit VersionStatsDialog(QWidget* parent = nullptr);

   private:
    static QString formatDuration(qint64 seconds);

    QTableWidget* m_table = nullptr;
    QLabel* m_totalLabel = nullptr;
};
