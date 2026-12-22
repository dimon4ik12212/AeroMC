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
#include "VersionStatsDialog.h"

#include <algorithm>

#include <QAbstractItemView>
#include <QFont>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

#include "Application.h"
#include "VersionPlaytimeManager.h"

namespace {

struct PlayTimeRow {
    QString version;
    qint64 seconds;
};

}  // namespace

VersionStatsDialog::VersionStatsDialog(QWidget* parent) : QDialog(parent)
{
    setWindowTitle(tr("Version Statistics"));
    setMinimumSize(440, 300);

    m_table = new QTableWidget(this);
    m_table->setColumnCount(2);
    m_table->setHorizontalHeaderLabels({ tr("Minecraft version"), tr("Play time") });
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_table->verticalHeader()->setVisible(false);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setAlternatingRowColors(true);

    QList<PlayTimeRow> rows;
    const auto playTimes = APPLICATION->versionPlaytimeManager()->playTimes();
    for (auto it = playTimes.constBegin(); it != playTimes.constEnd(); ++it) {
        rows.append({ it.key(), it.value() });
    }
    // the most played versions go first
    std::sort(rows.begin(), rows.end(), [](const PlayTimeRow& left, const PlayTimeRow& right) {
        return left.seconds > right.seconds;
    });

    const auto rowCount = static_cast<int>(rows.size());
    m_table->setRowCount(rowCount);
    qint64 total = 0;
    for (int row = 0; row < rowCount; ++row) {
        const auto& entry = rows.at(row);
        total += entry.seconds;

        auto* versionItem = new QTableWidgetItem(entry.version);
        m_table->setItem(row, 0, versionItem);

        auto* timeItem = new QTableWidgetItem(formatDuration(entry.seconds));
        timeItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_table->setItem(row, 1, timeItem);
    }

    m_totalLabel = new QLabel(tr("Total: %1").arg(formatDuration(total)), this);
    QFont totalFont = m_totalLabel->font();
    totalFont.setBold(true);
    m_totalLabel->setFont(totalFont);

    auto* closeButton = new QPushButton(tr("Close"), this);
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);
    auto* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch(1);
    buttonLayout->addWidget(closeButton);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(m_table, 1);
    layout->addWidget(m_totalLabel);
    layout->addLayout(buttonLayout);
}

QString VersionStatsDialog::formatDuration(qint64 seconds)
{
    const qint64 hours = seconds / 3600;
    const auto minutes = static_cast<int>((seconds % 3600) / 60);
    if (hours == 0) {
        return tr("%1 min").arg(minutes);
    }
    return tr("%1 h %2 min").arg(hours).arg(minutes);
}
