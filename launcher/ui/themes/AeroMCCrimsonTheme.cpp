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
#include "AeroMCCrimsonTheme.h"
#include "AeroMCThemePalette.h"

#include <QObject>

// Crimson rose accent on a dark crimson-tinted base
static const AeroMCThemePalette s_palette = {
    /* background      */ "#1a0f13",
    /* card            */ "#231519",
    /* cardAlt         */ "#2f1d22",
    /* border          */ "#432830",
    /* accent          */ "#f43f5e",
    /* accentHover     */ "#fb7185",
    /* accentPressed   */ "#e11d48",
    /* text            */ "#e6edf3",
    /* textDim         */ "#c49aa4",
};

QString AeroMCCrimsonTheme::id()
{
    return "aeromc_crimson";
}

QString AeroMCCrimsonTheme::name()
{
    return QObject::tr("AeroMC Crimson");
}

QString AeroMCCrimsonTheme::tooltip()
{
    return QObject::tr("Dark crimson theme with a rose-red accent.");
}

QPalette AeroMCCrimsonTheme::colorScheme()
{
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(s_palette.background));
    palette.setColor(QPalette::WindowText, QColor(s_palette.text));
    palette.setColor(QPalette::Base, QColor("#140b0e"));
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

double AeroMCCrimsonTheme::fadeAmount()
{
    return 0.35;
}

QColor AeroMCCrimsonTheme::fadeColor()
{
    return QColor(s_palette.background);
}

bool AeroMCCrimsonTheme::hasStyleSheet()
{
    return true;
}

QString AeroMCCrimsonTheme::appStyleSheet()
{
    return buildAeroMCThemeStyleSheet(s_palette);
}
