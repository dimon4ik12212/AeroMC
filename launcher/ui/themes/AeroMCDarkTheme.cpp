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
#include "AeroMCThemePalette.h"

#include <QObject>

// Palette taken from the AeroMC icon:
//   graphite background #11161d, cards #18202a, sky-blue accent #38bdf8
static const AeroMCThemePalette s_palette = {
    /* background      */ "#11161d",
    /* card            */ "#18202a",
    /* cardAlt         */ "#1e2833",
    /* border          */ "#253040",
    /* accent          */ "#38bdf8",
    /* accentHover     */ "#67ccfd",
    /* accentPressed   */ "#0ea5e9",
    /* text            */ "#e6edf3",
    /* textDim         */ "#93a4b5",
};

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
    palette.setColor(QPalette::Window, QColor(s_palette.background));
    palette.setColor(QPalette::WindowText, QColor(s_palette.text));
    palette.setColor(QPalette::Base, QColor("#0d1117"));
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
    palette.setColor(QPalette::HighlightedText, QColor("#05121b"));
    palette.setColor(QPalette::PlaceholderText, QColor(s_palette.textDim));
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor(s_palette.textDim));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(s_palette.textDim));
    return fadeInactive(palette, fadeAmount(), fadeColor());
}

double AeroMCDarkTheme::fadeAmount()
{
    return 0.35;
}

QColor AeroMCDarkTheme::fadeColor()
{
    return QColor(s_palette.background);
}

bool AeroMCDarkTheme::hasStyleSheet()
{
    return true;
}

QString AeroMCDarkTheme::appStyleSheet()
{
    return buildAeroMCThemeStyleSheet(s_palette);
}
