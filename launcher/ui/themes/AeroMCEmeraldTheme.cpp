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
#include "AeroMCEmeraldTheme.h"
#include "AeroMCThemePalette.h"

#include <QObject>

// Emerald green accent on a dark emerald-tinted base
static const AeroMCThemePalette s_palette = {
    /* background      */ "#0c1a14",
    /* card            */ "#10241b",
    /* cardAlt         */ "#153024",
    /* border          */ "#1f4030",
    /* accent          */ "#10b981",
    /* accentHover     */ "#34d399",
    /* accentPressed   */ "#059669",
    /* text            */ "#e6edf3",
    /* textDim         */ "#8fb3a3",
};

QString AeroMCEmeraldTheme::id()
{
    return "aeromc_emerald";
}

QString AeroMCEmeraldTheme::name()
{
    return QObject::tr("AeroMC Emerald");
}

QString AeroMCEmeraldTheme::tooltip()
{
    return QObject::tr("Dark emerald theme with a green accent.");
}

QPalette AeroMCEmeraldTheme::colorScheme()
{
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(s_palette.background));
    palette.setColor(QPalette::WindowText, QColor(s_palette.text));
    palette.setColor(QPalette::Base, QColor("#081410"));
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

double AeroMCEmeraldTheme::fadeAmount()
{
    return 0.35;
}

QColor AeroMCEmeraldTheme::fadeColor()
{
    return QColor(s_palette.background);
}

bool AeroMCEmeraldTheme::hasStyleSheet()
{
    return true;
}

QString AeroMCEmeraldTheme::appStyleSheet()
{
    return buildAeroMCThemeStyleSheet(s_palette);
}
