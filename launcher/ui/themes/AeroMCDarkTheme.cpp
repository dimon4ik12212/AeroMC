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
#include "AeroMCDarkTheme.h"

#include <QObject>

// Palette taken from the AeroMC icon:
//   graphite background #11161d, cards #18202a, sky-blue accent #38bdf8
static const char* s_background = "#11161d";
static const char* s_card = "#18202a";
static const char* s_cardAlt = "#1e2833";
static const char* s_border = "#253040";
static const char* s_accent = "#38bdf8";
static const char* s_accentHover = "#67ccfd";
static const char* s_accentPressed = "#0ea5e9";
static const char* s_text = "#e6edf3";
static const char* s_textDim = "#93a4b5";

QString AeroMCDarkTheme::id()
{
    return "aeromc_dark";
}

QString AeroMCDarkTheme::name()
{
    return QObject::tr("AeroMC Dark");
}

QString AeroMCDarkTheme::tooltip()
{
    return QObject::tr("Graphite dark theme with a sky-blue accent, matching the AeroMC icon.");
}

QPalette AeroMCDarkTheme::colorScheme()
{
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(s_background));
    palette.setColor(QPalette::WindowText, QColor(s_text));
    palette.setColor(QPalette::Base, QColor("#0d1117"));
    palette.setColor(QPalette::AlternateBase, QColor(s_card));
    palette.setColor(QPalette::ToolTipBase, QColor(s_card));
    palette.setColor(QPalette::ToolTipText, QColor(s_text));
    palette.setColor(QPalette::Text, QColor(s_text));
    palette.setColor(QPalette::Button, QColor(s_card));
    palette.setColor(QPalette::ButtonText, QColor(s_text));
    palette.setColor(QPalette::BrightText, QColor("#f87171"));
    palette.setColor(QPalette::Link, QColor(s_accent));
    palette.setColor(QPalette::LinkVisited, QColor(s_accentPressed));
    palette.setColor(QPalette::Highlight, QColor(s_accent));
    palette.setColor(QPalette::HighlightedText, QColor("#05121b"));
    palette.setColor(QPalette::PlaceholderText, QColor(s_textDim));
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor(s_textDim));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(s_textDim));
    return fadeInactive(palette, fadeAmount(), fadeColor());
}

double AeroMCDarkTheme::fadeAmount()
{
    return 0.35;
}

QColor AeroMCDarkTheme::fadeColor()
{
    return QColor(s_background);
}

bool AeroMCDarkTheme::hasStyleSheet()
{
    return true;
}

QString AeroMCDarkTheme::appStyleSheet()
{
    QString qss = QString::fromUtf8(R"aeromc(
/* ===== AeroMC Dark ===== */

QWidget {
    background-color: @BG@;
    color: @TEXT@;
}

/* --- Window / panels --- */
QMainWindow, QDialog {
    background-color: @BG@;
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
    border-radius: 10px;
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
    padding: 6px 14px;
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
    color: #05121b;
    border: 1px solid @ACCENT@;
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
    border-color: @ACCENT@;
    color: @ACCENT@;
}

/* --- Text inputs --- */
QLineEdit, QTextEdit, QPlainTextEdit, QSpinBox, QDoubleSpinBox, QDateEdit, QTimeEdit, QComboBox {
    background-color: #0d1117;
    color: @TEXT@;
    border: 1px solid @BORDER@;
    border-radius: 8px;
    padding: 5px 8px;
    selection-background-color: @ACCENT@;
    selection-color: #05121b;
}
QLineEdit:hover, QTextEdit:hover, QPlainTextEdit:hover,
QSpinBox:hover, QDoubleSpinBox:hover, QComboBox:hover {
    border-color: #33445a;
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
    selection-color: #05121b;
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
    background-color: #0d1117;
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
    background-color: #0d1117;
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
    color: #05121b;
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
    border-radius: 10px;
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
    border-bottom: 2px solid @ACCENT@;
}
QTabBar::tab:hover:!selected {
    color: @TEXT@;
    background-color: @CARD@;
}

/* --- Lists / trees / tables --- */
QListView, QTreeView, QTableView {
    background-color: #0d1117;
    alternate-background-color: @CARD@;
    color: @TEXT@;
    border: 1px solid @BORDER@;
    border-radius: 10px;
    gridline-color: @BORDER@;
    selection-background-color: @ACCENT@;
    selection-color: #05121b;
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
    color: #05121b;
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
    background-color: #0d1117;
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
QScrollBarCorner {
    background: none;
}
QSizeGrip {
    background: none;
}
)aeromc");

    qss.replace("@BG@", s_background);
    qss.replace("@CARD@", s_card);
    qss.replace("@CARD_ALT@", s_cardAlt);
    qss.replace("@BORDER@", s_border);
    qss.replace("@ACCENT_HOVER@", s_accentHover);
    qss.replace("@ACCENT_PRESSED@", s_accentPressed);
    qss.replace("@ACCENT@", s_accent);
    qss.replace("@TEXT_DIM@", s_textDim);
    qss.replace("@TEXT@", s_text);
    return qss;
}
