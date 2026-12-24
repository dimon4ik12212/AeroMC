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
#include "ScreenshotGalleryDialog.h"

#include <QButtonGroup>
#include <QClipboard>
#include <QDir>
#include <QEvent>
#include <QFrame>
#include <QGridLayout>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QLocale>
#include <QPainter>
#include <QPixmap>
#include <QPushButton>
#include <QScrollArea>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

namespace {
constexpr int s_thumbnailWidth = 160;
constexpr int s_thumbnailHeight = 90;
constexpr int s_gridColumns = 4;
}  // namespace

ScreenshotGalleryDialog::ScreenshotGalleryDialog(const QString& instanceName, const QString& screenshotsDir, QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Screenshots - %1").arg(instanceName));
    resize(880, 620);

    auto* layout = new QVBoxLayout(this);

    auto* scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    auto* container = new QWidget(scrollArea);
    auto* grid = new QGridLayout(container);
    grid->setContentsMargins(12, 12, 12, 12);
    grid->setSpacing(12);
    grid->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    scrollArea->setWidget(container);
    layout->addWidget(scrollArea, 1);

    const QDir dir(screenshotsDir);
    m_files = dir.entryInfoList({ QStringLiteral("*.png"), QStringLiteral("*.jpg"), QStringLiteral("*.jpeg"), QStringLiteral("*.webp"),
                                  QStringLiteral("*.bmp"), QStringLiteral("*.gif") },
                                QDir::Files | QDir::Readable, QDir::Time | QDir::Reversed);

    m_group = new QButtonGroup(this);
    m_group->setExclusive(true);

    if (m_files.isEmpty()) {
        auto* emptyLabel = new QLabel(tr("No screenshots found."), container);
        emptyLabel->setAlignment(Qt::AlignCenter);
        grid->addWidget(emptyLabel, 0, 0, 1, s_gridColumns);
    } else {
        for (int i = 0; i < m_files.size(); ++i) {
            const QFileInfo& info = m_files.at(i);
            auto* button = new QToolButton(container);
            button->setCheckable(true);
            button->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
            button->setIconSize(QSize(s_thumbnailWidth, s_thumbnailHeight));
            button->setFixedSize(s_thumbnailWidth + 16, s_thumbnailHeight + 44);
            button->setToolTip(info.fileName() + QStringLiteral("\n") + tr("Double-click to open the full preview"));

            // letterbox the thumbnail onto an exact-size canvas so nothing gets stretched
            QPixmap canvas(s_thumbnailWidth, s_thumbnailHeight);
            canvas.fill(Qt::transparent);
            const QPixmap source(info.absoluteFilePath());
            if (!source.isNull()) {
                QPainter painter(&canvas);
                const QPixmap scaled = source.scaled(canvas.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
                painter.drawPixmap((canvas.width() - scaled.width()) / 2, (canvas.height() - scaled.height()) / 2, scaled);
            }
            button->setIcon(QIcon(canvas));
            button->setText(QLocale().toString(info.lastModified(), QLocale::ShortFormat));

            m_group->addButton(button, i);
            button->installEventFilter(this);
            m_buttons.append(button);
            grid->addWidget(button, i / s_gridColumns, i % s_gridColumns);
        }

        m_buttons.first()->setChecked(true);
        m_selected = 0;

        connect(m_group, &QButtonGroup::idClicked, this, [this](int id) {
            m_selected = id;
            updateButtons();
        });
    }

    auto* buttonRow = new QHBoxLayout;
    m_openButton = new QPushButton(tr("Open"), this);
    m_copyButton = new QPushButton(tr("Copy to Clipboard"), this);
    auto* closeButton = new QPushButton(tr("Close"), this);
    buttonRow->addStretch(1);
    buttonRow->addWidget(m_openButton);
    buttonRow->addWidget(m_copyButton);
    buttonRow->addWidget(closeButton);
    layout->addLayout(buttonRow);

    connect(m_openButton, &QPushButton::clicked, this, [this] { openPreview(m_selected); });
    connect(m_copyButton, &QPushButton::clicked, this, [this] { copyToClipboard(m_selected); });
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);

    updateButtons();
}

bool ScreenshotGalleryDialog::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() == QEvent::MouseButtonDblClick) {
        const int index = m_buttons.indexOf(qobject_cast<QToolButton*>(watched));
        if (index >= 0) {
            openPreview(index);
            return true;
        }
    }
    return QDialog::eventFilter(watched, event);
}

void ScreenshotGalleryDialog::openPreview(int index)
{
    if (index < 0 || index >= m_files.size()) {
        return;
    }
    const QFileInfo info = m_files.at(index);
    const QPixmap image(info.absoluteFilePath());
    if (image.isNull()) {
        return;
    }

    QDialog preview(this);
    preview.setWindowTitle(info.fileName());
    preview.resize(1000, 700);

    auto* previewLayout = new QVBoxLayout(&preview);

    auto* previewScroll = new QScrollArea(&preview);
    previewScroll->setWidgetResizable(true);
    auto* imageLabel = new QLabel(previewScroll);
    imageLabel->setAlignment(Qt::AlignCenter);
    // the preview is scaled for display, but the clipboard always gets the full-size image
    imageLabel->setPixmap(image.scaled(QSize(1280, 720), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    previewScroll->setWidget(imageLabel);
    previewLayout->addWidget(previewScroll, 1);

    auto* dateLabel = new QLabel(QLocale().toString(info.lastModified(), QLocale::ShortFormat), &preview);
    dateLabel->setAlignment(Qt::AlignCenter);
    previewLayout->addWidget(dateLabel);

    auto* previewButtons = new QHBoxLayout;
    auto* copyButton = new QPushButton(tr("Copy to Clipboard"), &preview);
    auto* closeButton = new QPushButton(tr("Close"), &preview);
    previewButtons->addStretch(1);
    previewButtons->addWidget(copyButton);
    previewButtons->addWidget(closeButton);
    previewLayout->addLayout(previewButtons);

    connect(copyButton, &QPushButton::clicked, &preview, [&image, copyButton] {
        QGuiApplication::clipboard()->setPixmap(image);
        copyButton->setText(tr("Copied!"));
    });
    connect(closeButton, &QPushButton::clicked, &preview, &QDialog::accept);

    preview.exec();
}

void ScreenshotGalleryDialog::copyToClipboard(int index)
{
    if (index < 0 || index >= m_files.size()) {
        return;
    }
    const QPixmap image(m_files.at(index).absoluteFilePath());
    if (image.isNull()) {
        return;
    }
    QGuiApplication::clipboard()->setPixmap(image);

    m_copyButton->setText(tr("Copied!"));
    QTimer::singleShot(1500, this, [this] { m_copyButton->setText(tr("Copy to Clipboard")); });
}

void ScreenshotGalleryDialog::updateButtons()
{
    const bool hasSelection = m_selected >= 0 && m_selected < m_files.size();
    m_openButton->setEnabled(hasSelection);
    m_copyButton->setEnabled(hasSelection);
}
