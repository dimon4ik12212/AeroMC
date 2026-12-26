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
#include "AeroMCBreezeOLEDTheme.h"
#include "AeroMCThemePalette.h"

#include <QObject>

// True-black Breeze variant: sky-blue accents on an OLED canvas with translucent glass cards
static const AeroMCThemePalette s_palette = {
    /* background      */ "#000000",
    /* card            */ "#0c141f",
    /* cardAlt         */ "#121c2a",
    /* border          */ "#1c2a3a",
    /* accent          */ "#38bdf8",
    /* accentHover     */ "#7dd3fc",
    /* accentPressed   */ "#0ea5e9",
    /* text            */ "#e2e8f0",
    /* textDim         */ "#8ea0b5",
    /* detail          */ "#f472b6",
    /* input           */ "#0a121d",
    /* onAccent        */ "#082f49",
    /* borderHover     */ "#38bdf8",
    /* radius          */ "8px",
    // Translucent QSS-only surfaces: the cards, inputs and borders read as frosted glass on black
    /* qssCard         */ "rgba(56, 189, 248, 0.055)",
    /* qssCardAlt      */ "rgba(148, 163, 184, 0.10)",
    /* qssBorder       */ "rgba(148, 163, 184, 0.16)",
    /* qssInput        */ "rgba(148, 163, 184, 0.09)",
};

QString AeroMCBreezeOLEDTheme::id()
{
    return "aeromc_breeze_oled";
}

QString AeroMCBreezeOLEDTheme::name()
{
    return QObject::tr("AeroMC Breeze OLED");
}

QString AeroMCBreezeOLEDTheme::tooltip()
{
    return QObject::tr("True-black Breeze theme with sky-blue accents and translucent glass cards.");
}

QPalette AeroMCBreezeOLEDTheme::colorScheme()
{
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(s_palette.background));
    palette.setColor(QPalette::WindowText, QColor(s_palette.text));
    palette.setColor(QPalette::Base, QColor(s_palette.input));
    palette.setColor(QPalette::AlternateBase, QColor(s_palette.cardAlt));
    palette.setColor(QPalette::ToolTipBase, QColor(s_palette.card));
    palette.setColor(QPalette::ToolTipText, QColor(s_palette.text));
    palette.setColor(QPalette::Text, QColor(s_palette.text));
    palette.setColor(QPalette::Button, QColor(s_palette.card));
    palette.setColor(QPalette::ButtonText, QColor(s_palette.text));
    palette.setColor(QPalette::BrightText, QColor("#f87171"));
    palette.setColor(QPalette::Link, QColor(s_palette.accent));
    palette.setColor(QPalette::LinkVisited, QColor(s_palette.accentPressed));
    palette.setColor(QPalette::Highlight, QColor(s_palette.accent));
    palette.setColor(QPalette::HighlightedText, QColor(s_palette.onAccent));
    palette.setColor(QPalette::PlaceholderText, QColor(s_palette.textDim));
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor(s_palette.textDim));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(s_palette.textDim));
    return fadeInactive(palette, fadeAmount(), fadeColor());
}

double AeroMCBreezeOLEDTheme::fadeAmount()
{
    return 0.35;
}

QColor AeroMCBreezeOLEDTheme::fadeColor()
{
    return QColor(s_palette.background);
}

bool AeroMCBreezeOLEDTheme::hasStyleSheet()
{
    return true;
}

QString AeroMCBreezeOLEDTheme::appStyleSheet()
{
    return buildAeroMCThemeStyleSheet(s_palette);
}
