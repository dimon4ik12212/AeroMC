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

#include <QByteArray>
#include <QJsonObject>
#include <QLocalSocket>
#include <QObject>
#include <QStringList>

/**
 * Discord Rich Presence client used by AeroMC.
 *
 * It talks straight to the local Discord client over the Discord IPC transport - a named pipe on
 * Windows (`\\.\pipe\discord-ipc-0`) and a unix domain socket on Linux/macOS - so no third party
 * library is needed and the cross platform CMake build stays untouched. Every frame on the wire is
 * `[length: u32 little endian][opcode: u8][json payload]`, see
 * https://discord.com/developers/docs/topics/rpc-ipc-transport
 */
class DiscordRPC : public QObject {
    Q_OBJECT

   public:
    explicit DiscordRPC(QObject* parent = nullptr);

    /** Starts publishing presence, unless the feature is turned off in the settings. */
    void start();
    /** Clears the presence in Discord and stops publishing it. */
    void stop();

    /** The default presence - the launcher is sitting in the main menu. */
    void setMenuStatus();
    /** The game is running: "Playing <instance> (<minecraft version>)". */
    void setGameStatus(const QString& instanceName, const QString& gameVersion);

   signals:
    void connected();
    void disconnected();

   private:
    QStringList candidateAddresses() const;

    void connectToDiscord();
    void tryNextCandidate();
    void killSocket();
    void connectionLost();
    void scheduleRetry();

    void onConnected();
    void onDisconnected();
    void onReadyRead();
    void onSocketError(QLocalSocket::LocalSocketError socketError);
    void handleFrame(quint8 opcode, const QByteArray& payload);

    void fillMenuActivity();
    void sendActivity();
    void writePacket(quint8 opcode, const QByteArray& payload);

    QJsonObject buildActivity(const QString& details, const QString& state) const;

   private:
    QLocalSocket* m_socket = nullptr;
    QStringList m_candidates;
    QByteArray m_readBuffer;
    QJsonObject m_activity;
    int m_candidateIndex = 0;
    quint64 m_generation = 0;
    qint64 m_startTimestamp = 0;
    bool m_enabled = false;
    bool m_handshook = false;
    bool m_activityValid = false;
    bool m_retryPending = false;
};
