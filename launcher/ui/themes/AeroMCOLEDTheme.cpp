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
#include "AeroMCOLEDTheme.h"
#include "AeroMCThemePalette.h"

#include <QObject>

// True-black OLED background with a neutral light-grey accent
static const AeroMCThemePalette s_palette = {
    /* background      */ "#09090b",
    /* card            */ "#121214",
    /* cardAlt         */ "#1a1a1e",
    /* border          */ "#27272a",
    /* accent          */ "#e4e4e7",
    /* accentHover     */ "#fafafa",
    /* accentPressed   */ "#a1a1aa",
    /* text            */ "#fafafa",
    /* textDim         */ "#a1a1aa",
};

QString AeroMCOLEDTheme::id()
{
    return "aeromc_oled";
}

QString AeroMCOLEDTheme::name()
{
    return QObject::tr("AeroMC OLED");
}

QString AeroMCOLEDTheme::tooltip()
{
    return QObject::tr("True-black OLED theme with a neutral light accent.");
}

QPalette AeroMCOLEDTheme::colorScheme()
{
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(s_palette.background));
    palette.setColor(QPalette::WindowText, QColor(s_palette.text));
    palette.setColor(QPalette::Base, QColor("#000000"));
    palette.setColor(QPalette::AlternateBase, QColor(s_palette.card));
    palette.setColor(QPalette::ToolTipBase, QColor(s_palette.card));
    palette.setColor(QPalette::ToolTipText, QColor(s_palette.text));
    palette.setColor(QPalette::Text, QColor(s_palette.text));
    palette.setColor(QPalette::Button, QColor(s_palette.card));
    palette.setColor(QPalette::ButtonText, QColor(s_palette.text));
    palette.setColor(QPalette::BrightText, QColor("#f87171"));
    palette.setColor(QPalette::Link, QColor(s_palette.accent));
    palette.setColor(QPalette::LinkVisited, QColor(s_palette.accentPressed));
    palette.setColor(QPalette::Highlight, QColor(s_palette.accent));
    palette.setColor(QPalette::HighlightedText, QColor("#09090b"));
    palette.setColor(QPalette::PlaceholderText, QColor(s_palette.textDim));
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor(s_palette.textDim));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(s_palette.textDim));
    return fadeInactive(palette, fadeAmount(), fadeColor());
}

double AeroMCOLEDTheme::fadeAmount()
{
    return 0.35;
}

QColor AeroMCOLEDTheme::fadeColor()
{
    return QColor(s_palette.background);
}

bool AeroMCOLEDTheme::hasStyleSheet()
{
    return true;
}

QString AeroMCOLEDTheme::appStyleSheet()
{
    return buildAeroMCThemeStyleSheet(s_palette);
}
