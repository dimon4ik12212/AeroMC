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
#pragma once

#include <QColor>
#include <QVector>
#include <QWidget>

class QTimer;

// AeroMC: transparent overlay that draws falling snow over the main window
class SnowfallOverlay : public QWidget {
    Q_OBJECT
   public:
    explicit SnowfallOverlay(QWidget* parent = nullptr);
    ~SnowfallOverlay() override;

    void start();
    void stop();
    /** AeroMC: freeze/unfreeze the animation without losing the current frame (used by Aero Boost). */
    void setPaused(bool paused);

   protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

   private:
    struct Flake {
        double x;
        double y;
        double radius;
        double speed;
        double swayAmplitude;
        double swayPhase;
        double opacity;
    };

    void seedFlakes();
    void advance(double dtSeconds);

    QVector<Flake> m_flakes;
    QTimer* m_timer = nullptr;
    qint64 m_lastTickNs = 0;
    bool m_running = false;
    bool m_paused = false;
};
