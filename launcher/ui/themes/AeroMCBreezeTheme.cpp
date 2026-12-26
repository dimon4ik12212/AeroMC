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
#include "AeroMCBreezeTheme.h"
#include "AeroMCThemePalette.h"

#include <QObject>

// Light, airy theme: near-white background, sky-blue accent and soft pink details
static const AeroMCThemePalette s_palette = {
    /* background      */ "#f8fafc",
    /* card            */ "#ffffff",
    /* cardAlt         */ "#f1f5f9",
    /* border          */ "#e2e8f0",
    /* accent          */ "#38bdf8",
    /* accentHover     */ "#7dd3fc",
    /* accentPressed   */ "#0ea5e9",
    /* text            */ "#0f172a",
    /* textDim         */ "#64748b",
    /* detail          */ "#f472b6",
    /* input           */ "#f1f5f9",
    /* onAccent        */ "#082f49",
    /* borderHover     */ "#bae6fd",
    /* radius          */ "8px",
};

QString AeroMCBreezeTheme::id()
{
    return "aeromc_breeze";
}

QString AeroMCBreezeTheme::name()
{
    return QObject::tr("AeroMC Breeze");
}

QString AeroMCBreezeTheme::tooltip()
{
    return QObject::tr("Light airy theme with sky-blue accents and soft pink details.");
}

QPalette AeroMCBreezeTheme::colorScheme()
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
    palette.setColor(QPalette::BrightText, QColor("#be185d"));
    palette.setColor(QPalette::Link, QColor(s_palette.accent));
    palette.setColor(QPalette::LinkVisited, QColor(s_palette.accentPressed));
    palette.setColor(QPalette::Highlight, QColor(s_palette.accent));
    palette.setColor(QPalette::HighlightedText, QColor(s_palette.onAccent));
    palette.setColor(QPalette::PlaceholderText, QColor(s_palette.textDim));
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor(s_palette.textDim));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(s_palette.textDim));
    return fadeInactive(palette, fadeAmount(), fadeColor());
}

double AeroMCBreezeTheme::fadeAmount()
{
    return 0.35;
}

QColor AeroMCBreezeTheme::fadeColor()
{
    return QColor(s_palette.background);
}

bool AeroMCBreezeTheme::hasStyleSheet()
{
    return true;
}

QString AeroMCBreezeTheme::appStyleSheet()
{
    return buildAeroMCThemeStyleSheet(s_palette);
}
