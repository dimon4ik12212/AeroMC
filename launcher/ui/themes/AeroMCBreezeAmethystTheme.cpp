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
#include "AeroMCBreezeAmethystTheme.h"
#include "AeroMCThemePalette.h"

#include <QObject>

// Dark amethyst-tinted Breeze variant: purple accents on a deep violet base with soft pink details
static const AeroMCThemePalette s_palette = {
    /* background      */ "#120d1c",
    /* card            */ "#1c1527",
    /* cardAlt         */ "#251d33",
    /* border          */ "#332a45",
    /* accent          */ "#a855f7",
    /* accentHover     */ "#c084fc",
    /* accentPressed   */ "#9333ea",
    /* text            */ "#e6edf3",
    /* textDim         */ "#a794c4",
    /* detail          */ "#f472b6",
    /* input           */ "#150f1e",
    /* onAccent        */ "#1c0a33",
    /* borderHover     */ "#c084fc",
    /* radius          */ "8px",
};

QString AeroMCBreezeAmethystTheme::id()
{
    return "aeromc_breeze_amethyst";
}

QString AeroMCBreezeAmethystTheme::name()
{
    return QObject::tr("AeroMC Breeze Amethyst");
}

QString AeroMCBreezeAmethystTheme::tooltip()
{
    return QObject::tr("Dark amethyst-tinted Breeze theme with purple accents and soft pink details.");
}

QPalette AeroMCBreezeAmethystTheme::colorScheme()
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

double AeroMCBreezeAmethystTheme::fadeAmount()
{
    return 0.35;
}

QColor AeroMCBreezeAmethystTheme::fadeColor()
{
    return QColor(s_palette.background);
}

bool AeroMCBreezeAmethystTheme::hasStyleSheet()
{
    return true;
}

QString AeroMCBreezeAmethystTheme::appStyleSheet()
{
    return buildAeroMCThemeStyleSheet(s_palette);
}
