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
#include "AeroMCAmethystTheme.h"
#include "AeroMCThemePalette.h"

#include <QObject>

// Amethyst purple accent on a dark purple-tinted base
static const AeroMCThemePalette s_palette = {
    /* background      */ "#150f1e",
    /* card            */ "#1c1527",
    /* cardAlt         */ "#251d33",
    /* border          */ "#332a45",
    /* accent          */ "#a855f7",
    /* accentHover     */ "#c084fc",
    /* accentPressed   */ "#9333ea",
    /* text            */ "#e6edf3",
    /* textDim         */ "#a794c4",
};

QString AeroMCAmethystTheme::id()
{
    return "aeromc_amethyst";
}

QString AeroMCAmethystTheme::name()
{
    return QObject::tr("AeroMC Amethyst");
}

QString AeroMCAmethystTheme::tooltip()
{
    return QObject::tr("Dark amethyst theme with a purple accent.");
}

QPalette AeroMCAmethystTheme::colorScheme()
{
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(s_palette.background));
    palette.setColor(QPalette::WindowText, QColor(s_palette.text));
    palette.setColor(QPalette::Base, QColor("#0f0a17"));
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

double AeroMCAmethystTheme::fadeAmount()
{
    return 0.35;
}

QColor AeroMCAmethystTheme::fadeColor()
{
    return QColor(s_palette.background);
}

bool AeroMCAmethystTheme::hasStyleSheet()
{
    return true;
}

QString AeroMCAmethystTheme::appStyleSheet()
{
    return buildAeroMCThemeStyleSheet(s_palette);
}
