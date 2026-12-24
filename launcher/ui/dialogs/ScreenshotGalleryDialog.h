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
#include <QFileInfo>
#include <QList>

class QButtonGroup;
class QGridLayout;
class QPushButton;
class QToolButton;

// AeroMC: gallery of the instance's screenshots - a grid of thumbnails with capture dates,
// a big preview for any of them and one-click copying to the clipboard.
class ScreenshotGalleryDialog : public QDialog {
    Q_OBJECT
   public:
    ScreenshotGalleryDialog(const QString& instanceName, const QString& screenshotsDir, QWidget* parent = nullptr);

   protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

   private:
    void openPreview(int index);
    void copyToClipboard(int index);
    void updateButtons();

    QList<QFileInfo> m_files;
    QList<QToolButton*> m_buttons;
    QButtonGroup* m_group = nullptr;
    QPushButton* m_openButton = nullptr;
    QPushButton* m_copyButton = nullptr;
    int m_selected = -1;
};
