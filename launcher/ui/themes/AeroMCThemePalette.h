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

// Palette struct for all AeroMC variants (Dark, Emerald, Amethyst, Crimson, OLED, Breeze)
struct AeroMCThemePalette {
    const char* background;
    const char* card;
    const char* cardAlt;
    const char* border;
    const char* accent;
    const char* accentHover;
    const char* accentPressed;
    const char* text;
    const char* textDim;
    // Optional tokens; the defaults keep the original dark AeroMC look.
    const char* detail = nullptr;          // secondary accent (soft pink details in Breeze)
    const char* input = "#0d1117";         // text inputs, lists and progress bars
    const char* onAccent = "#05121b";      // text drawn on top of the accent color
    const char* borderHover = "#33445a";   // hovered input border
    const char* radius = "10px";           // cards, tabs and lists corner radius
};

// Builds the QSS stylesheet for any AeroMC variant using the shared token template
inline QString buildAeroMCThemeStyleSheet(const AeroMCThemePalette& palette)
{
    QString qss = QString::fromUtf8(R"aeromc(
/* ===== AeroMC ===== */

QWidget {
    background-color: @BG@;
    color: @TEXT@;
}

/* --- Window / panels --- */
QMainWindow, QDialog {
    background-color: @BG@;
}

/* AeroMC: custom frameless title bar */
#aeroTitleBar {
    background-color: @CARD@;
    border-bottom: 1px solid @BORDER@;
}
#aeroTitleLogo {
    background-color: transparent;
}
#aeroTitleLabel {
    background-color: transparent;
    color: @TEXT@;
    font-size: 13px;
    font-weight: 700;
}

QToolTip {
    background-color: @CARD@;
    color: @TEXT@;
    border: 1px solid @BORDER@;
    border-radius: 6px;
    padding: 6px 8px;
}

/* --- Cards --- */
QGroupBox {
    background-color: @CARD@;
    border: 1px solid @BORDER@;
    border-radius: @RADIUS@;
    margin-top: 14px;
    padding-top: 6px;
}
QGroupBox::title {
    subcontrol-origin: margin;
    left: 12px;
    padding: 0 6px;
    color: @TEXT_DIM@;
}

/* --- Buttons: smooth rounded corners --- */
QPushButton {
    background-color: @CARD@;
    color: @TEXT@;
    border: 1px solid @BORDER@;
    border-radius: 8px;
    padding: 3px 14px;
    min-height: 20px;
}
QPushButton:hover {
    background-color: @CARD_ALT@;
    border-color: @ACCENT@;
}
QPushButton:pressed {
    background-color: @ACCENT_PRESSED@;
}
QPushButton:focus {
    border-color: @ACCENT@;
}
QPushButton:disabled {
    background-color: @BG@;
    color: @TEXT_DIM@;
    border-color: @BORDER@;
}
QPushButton[primary="true"],
QPushButton#primaryButton {
    background-color: @ACCENT@;
    color: @ON_ACCENT@;
    border: 1px solid @DETAIL@;
    font-weight: 600;
}
QPushButton[primary="true"]:hover,
QPushButton#primaryButton:hover {
    background-color: @ACCENT_HOVER@;
    border-color: @ACCENT_HOVER@;
}
QPushButton[primary="true"]:pressed,
QPushButton#primaryButton:pressed {
    background-color: @ACCENT_PRESSED@;
    border-color: @ACCENT_PRESSED@;
}

QToolButton {
    background-color: transparent;
    border: 1px solid transparent;
    border-radius: 8px;
    padding: 4px 6px;
}
QToolButton:hover {
    background-color: @CARD@;
    border-color: @BORDER@;
}
QToolButton:pressed {
    background-color: @CARD_ALT@;
}
QToolButton:checked {
    background-color: @CARD@;
    border-color: @DETAIL@;
    color: @DETAIL@;
}

/* AeroMC: instance toolbar (left panel) - left-aligned buttons, labels clipped at the bottom */
#instanceToolBar QToolButton {
    padding: 4px 8px;
    min-height: 28px;
    text-align: left;
}
/* AeroMC: the sidebar buttons paint their own animated highlight in WideBar */
#instanceToolBar QToolButton,
#instanceToolBar QToolButton:hover,
#instanceToolBar QToolButton:pressed,
#instanceToolBar QToolButton:checked {
    background-color: transparent;
    border-color: transparent;
}
#instanceToolBar QToolButton:checked {
    color: @DETAIL@;
}
/* AeroMC: the instance icon button keeps its exact 96x96 footprint inside the sidebar */
#instanceToolBar QToolButton#changeIconButton {
    padding: 0px;
    min-height: 0px;
    text-align: center;
}

/* AeroMC: instance name field (left panel) - centered, keeps the text from clipping at the bottom */
#nameLabel QTextEdit {
    padding: 2px 4px;
    min-height: 24px;
}

/* --- Text inputs --- */
QLineEdit, QTextEdit, QPlainTextEdit, QSpinBox, QDoubleSpinBox, QDateEdit, QTimeEdit, QComboBox {
    background-color: @INPUT@;
    color: @TEXT@;
    border: 1px solid @BORDER@;
    border-radius: 8px;
    padding: 5px 8px;
    selection-background-color: @ACCENT@;
    selection-color: @ON_ACCENT@;
}
QTextEdit, QPlainTextEdit {
    background-color: @INPUT@;
    border: 1px solid @BORDER@;
}
QLineEdit:hover, QTextEdit:hover, QPlainTextEdit:hover,
QSpinBox:hover, QDoubleSpinBox:hover, QComboBox:hover {
    border-color: @BORDER_HOVER@;
}
QLineEdit:focus, QTextEdit:focus, QPlainTextEdit:focus,
QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus {
    border-color: @ACCENT@;
}
QLineEdit:disabled, QTextEdit:disabled, QPlainTextEdit:disabled,
QSpinBox:disabled, QComboBox:disabled {
    background-color: @BG@;
    color: @TEXT_DIM@;
}

QComboBox::drop-down {
    subcontrol-origin: padding;
    subcontrol-position: center right;
    width: 22px;
    border: none;
}
QComboBox::down-arrow {
    image: none;
    border-left: 4px solid transparent;
    border-right: 4px solid transparent;
    border-top: 5px solid @TEXT_DIM@;
    width: 0px;
    height: 0px;
    margin-right: 8px;
}
QComboBox QAbstractItemView {
    background-color: @CARD@;
    color: @TEXT@;
    border: 1px solid @BORDER@;
    border-radius: 8px;
    selection-background-color: @ACCENT@;
    selection-color: @ON_ACCENT@;
    outline: none;
}

/* --- Check / radio --- */
QCheckBox, QRadioButton {
    spacing: 8px;
    background-color: transparent;
}
QCheckBox::indicator, QRadioButton::indicator {
    width: 16px;
    height: 16px;
}
QCheckBox::indicator {
    border: 1px solid @BORDER@;
    border-radius: 4px;
    background-color: @INPUT@;
}
QCheckBox::indicator:hover {
    border-color: @ACCENT@;
}
QCheckBox::indicator:checked {
    background-color: @ACCENT@;
    border-color: @ACCENT@;
}
QRadioButton::indicator {
    border: 1px solid @BORDER@;
    border-radius: 9px;
    background-color: @INPUT@;
}
QRadioButton::indicator:hover {
    border-color: @ACCENT@;
}
QRadioButton::indicator:checked {
    background-color: @ACCENT@;
    border-color: @ACCENT@;
}

/* --- Menus --- */
QMenuBar {
    background-color: @BG@;
    border-bottom: 1px solid @BORDER@;
}
QMenuBar::item {
    background-color: transparent;
    border-radius: 6px;
    padding: 5px 10px;
}
QMenuBar::item:selected {
    background-color: @CARD@;
    color: @ACCENT@;
}
QMenuBar::item:pressed {
    background-color: @CARD_ALT@;
}

QMenu {
    background-color: @CARD@;
    color: @TEXT@;
    border: 1px solid @BORDER@;
    border-radius: 8px;
    padding: 6px;
}
QMenu::item {
    background-color: transparent;
    border-radius: 6px;
    padding: 6px 26px 6px 12px;
}
QMenu::item:selected {
    background-color: @ACCENT@;
    color: @ON_ACCENT@;
}
QMenu::item:disabled {
    color: @TEXT_DIM@;
}
QMenu::separator {
    height: 1px;
    background-color: @BORDER@;
    margin: 5px 8px;
}

/* --- Tabs --- */
QTabWidget::pane {
    background-color: @CARD@;
    border: 1px solid @BORDER@;
    border-radius: @RADIUS@;
    top: -1px;
}
QTabBar::tab {
    background-color: transparent;
    color: @TEXT_DIM@;
    border: 1px solid transparent;
    border-bottom: 2px solid transparent;
    padding: 7px 16px;
    margin-right: 2px;
}
QTabBar::tab:selected {
    color: @ACCENT@;
    border-bottom: 2px solid @DETAIL@;
}
QTabBar::tab:hover:!selected {
    color: @TEXT@;
    background-color: @CARD@;
}

/* --- Lists / trees / tables --- */
QListView, QTreeView, QTableView {
    background-color: @INPUT@;
    alternate-background-color: @CARD@;
    color: @TEXT@;
    border: 1px solid @BORDER@;
    border-radius: @RADIUS@;
    gridline-color: @BORDER@;
    selection-background-color: @ACCENT@;
    selection-color: @ON_ACCENT@;
    outline: none;
}
QListView::item, QTreeView::item, QTableView::item {
    padding: 4px 6px;
    border-radius: 6px;
}
QListView::item:hover, QTreeView::item:hover, QTableView::item:hover {
    background-color: @CARD_ALT@;
}
QListView::item:selected, QTreeView::item:selected, QTableView::item:selected {
    background-color: @ACCENT@;
    color: @ON_ACCENT@;
}
QHeaderView::section {
    background-color: @CARD@;
    color: @TEXT_DIM@;
    border: none;
    border-right: 1px solid @BORDER@;
    border-bottom: 1px solid @BORDER@;
    padding: 6px 8px;
}

/* --- Scroll bars --- */
QScrollBar:vertical {
    background-color: @BG@;
    width: 12px;
    margin: 0;
    border-radius: 6px;
}
QScrollBar::handle:vertical {
    background-color: @BORDER@;
    min-height: 30px;
    border-radius: 6px;
}
QScrollBar::handle:vertical:hover {
    background-color: @ACCENT@;
}
QScrollBar:horizontal {
    background-color: @BG@;
    height: 12px;
    margin: 0;
    border-radius: 6px;
}
QScrollBar::handle:horizontal {
    background-color: @BORDER@;
    min-width: 30px;
    border-radius: 6px;
}
QScrollBar::handle:horizontal:hover {
    background-color: @ACCENT@;
}
QScrollBar::add-line, QScrollBar::sub-line {
    width: 0;
    height: 0;
}
QScrollBar::add-page, QScrollBar::sub-page {
    background: none;
}

/* --- Sliders / progress --- */
QSlider::groove:horizontal {
    height: 6px;
    background-color: @BORDER@;
    border-radius: 3px;
}
QSlider::sub-page:horizontal {
    background-color: @ACCENT@;
    border-radius: 3px;
}
QSlider::handle:horizontal {
    background-color: @ACCENT@;
    width: 14px;
    height: 14px;
    margin: -5px 0;
    border-radius: 7px;
}
QSlider::handle:horizontal:hover {
    background-color: @ACCENT_HOVER@;
}

QProgressBar {
    background-color: @INPUT@;
    border: 1px solid @BORDER@;
    border-radius: 8px;
    text-align: center;
    color: @TEXT@;
    height: 18px;
}
QProgressBar::chunk {
    background-color: @ACCENT@;
    border-radius: 7px;
}

/* --- Splitter / dock --- */
QSplitter::handle {
    background-color: @BORDER@;
}
QSplitter::handle:horizontal {
    width: 1px;
}
QSplitter::handle:vertical {
    height: 1px;
}
QDockWidget::title {
    background-color: @CARD@;
    padding: 6px;
    border-radius: 6px;
}

/* --- Status bar / misc --- */
QStatusBar {
    background-color: @BG@;
    border-top: 1px solid @BORDER@;
}
QToolBar {
    background-color: @BG@;
    border: none;
    spacing: 6px;
}

/* AeroMC: compact status strip directly below the main toolbar */
QToolBar#aeroStatusStripBar {
    background-color: @BG@;
    border: none;
    padding: 2px 10px 6px 10px;
    spacing: 0px;
}
QWidget#aeroStatusStrip {
    background-color: @CARD@;
    border: 1px solid @BORDER@;
    border-radius: 8px;
}
QFrame#aeroStatusAccent {
    background-color: @ACCENT@;
    border: none;
    border-radius: 1px;
}
QLabel#aeroStatusInfoLabel {
    background-color: transparent;
    color: @TEXT_DIM@;
    font-size: 11px;
    font-weight: 600;
    padding: 3px 10px 3px 8px;
}
QScrollBarCorner {
    background: none;
}
QSizeGrip {
    background: none;
}
)aeromc");

    const char* detail = palette.detail != nullptr ? palette.detail : palette.accent;
    const char* radius = palette.radius != nullptr ? palette.radius : "10px";

    qss.replace("@BG@", palette.background);
    qss.replace("@CARD@", palette.card);
    qss.replace("@CARD_ALT@", palette.cardAlt);
    qss.replace("@BORDER_HOVER@", palette.borderHover);
    qss.replace("@BORDER@", palette.border);
    qss.replace("@ACCENT_HOVER@", palette.accentHover);
    qss.replace("@ACCENT_PRESSED@", palette.accentPressed);
    qss.replace("@ACCENT@", palette.accent);
    qss.replace("@ON_ACCENT@", palette.onAccent);
    qss.replace("@INPUT@", palette.input);
    qss.replace("@DETAIL@", detail);
    qss.replace("@RADIUS@", radius);
    qss.replace("@TEXT_DIM@", palette.textDim);
    qss.replace("@TEXT@", palette.text);
    return qss;
}
