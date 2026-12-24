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
#include "SnowfallOverlay.h"

#include <QDateTime>
#include <QPainter>
#include <QPaintEvent>
#include <QRandomGenerator>
#include <QTimer>
#include <QtGlobal>
#include <QtMath>

namespace {
// ~60 FPS
constexpr int s_frameIntervalMs = 16;
constexpr int s_targetFlakeCount = 120;
constexpr double s_gravityPixelsPerSecond = 40.0;
}  // namespace

SnowfallOverlay::SnowfallOverlay(QWidget* parent) : QWidget(parent)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_NoSystemBackground);
    setFocusPolicy(Qt::NoFocus);

    m_timer = new QTimer(this);
    m_timer->setInterval(s_frameIntervalMs);
    connect(m_timer, &QTimer::timeout, this, [this]() {
        const qint64 nowNs = QDateTime::currentMSecsSinceEpoch() * 1000000LL;
        if (m_lastTickNs == 0) {
            m_lastTickNs = nowNs;
        }
        const double dt = static_cast<double>(nowNs - m_lastTickNs) / 1e9;
        m_lastTickNs = nowNs;
        advance(dt);
        update();
    });

    // Flakes are seeded lazily on the first resize once the widget has a real size.
}

SnowfallOverlay::~SnowfallOverlay()
{
    stop();
}

void SnowfallOverlay::start()
{
    if (m_running) {
        return;
    }
    // Seed lazily: the widget may be constructed before it has a real size
    if (m_flakes.isEmpty() && width() > 0 && height() > 0) {
        seedFlakes();
    }
    m_running = true;
    m_lastTickNs = 0;
    show();
    raise();
    if (!m_paused) {
        m_timer->start();
    }
    update();
}

void SnowfallOverlay::stop()
{
    m_running = false;
    m_timer->stop();
    // Clear the last painted frame so no frozen snowflakes remain on screen
    m_flakes.clear();
    update();
}

void SnowfallOverlay::setPaused(bool paused)
{
    if (m_paused == paused) {
        return;
    }
    m_paused = paused;
    if (m_paused) {
        // Aero Boost: freeze in place - keep the flakes, just stop ticking
        m_timer->stop();
    } else if (m_running) {
        m_lastTickNs = 0;  // do not advance by the whole pause duration on the next tick
        m_timer->start();
    }
}

void SnowfallOverlay::seedFlakes()
{
    m_flakes.clear();
    m_flakes.reserve(s_targetFlakeCount);
    auto* rng = QRandomGenerator::global();
    for (int i = 0; i < s_targetFlakeCount; ++i) {
        Flake flake;
        flake.x = rng->generateDouble() * width();
        flake.y = rng->generateDouble() * height();
        flake.radius = 1.0 + rng->generateDouble() * 2.5;
        flake.speed = s_gravityPixelsPerSecond * (0.6 + rng->generateDouble() * 0.8);
        flake.swayAmplitude = 8.0 + rng->generateDouble() * 16.0;
        flake.swayPhase = rng->generateDouble() * 6.283185307179586;
        flake.opacity = 0.25 + rng->generateDouble() * 0.45;
        m_flakes.append(flake);
    }
}

void SnowfallOverlay::advance(double dtSeconds)
{
    if (dtSeconds <= 0.0 || dtSeconds > 0.25) {
        return;  // ignore huge gaps (e.g. after a pause)
    }
    const double h = height();
    const double w = width();
    for (auto& flake : m_flakes) {
        flake.y += flake.speed * dtSeconds;
        flake.swayPhase += dtSeconds * 1.5;
        if (flake.y - flake.radius > h) {
            flake.y = -flake.radius;
            flake.x = QRandomGenerator::global()->generateDouble() * w;
        }
    }
}

void SnowfallOverlay::paintEvent([[maybe_unused]] QPaintEvent* event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const double w = width();
    for (const auto& flake : m_flakes) {
        const double sway = qSin(flake.swayPhase) * flake.swayAmplitude;
        const double cx = flake.x + sway;
        if (cx < -10.0 || cx > w + 10.0) {
            continue;
        }
        QColor color(255, 255, 255, static_cast<int>(flake.opacity * 255.0));
        painter.setPen(Qt::NoPen);
        painter.setBrush(color);
        painter.drawEllipse(QPointF(cx, flake.y), flake.radius, flake.radius);
    }
}

void SnowfallOverlay::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    // Seed on the first resize with a real size, but only while the effect is on
    // (a stopped overlay keeps its flakes cleared so nothing freezes on screen)
    if (m_running && m_flakes.isEmpty() && width() > 0 && height() > 0) {
        seedFlakes();
    }
}
