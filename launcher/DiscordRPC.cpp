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

#include "DiscordRPC.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QLocalSocket>
#include <QStringList>
#include <QTimer>
#include <QUuid>
#include <QtGlobal>

#include "Application.h"
#include "settings/SettingsObject.h"

// Discord application AeroMC is registered under - the "aeromc_logo" rich presence asset is
// uploaded to that application
static constexpr const char* s_clientId = "1584656568081711227";
static constexpr const char* s_largeImageKey = "aeromc_logo";

// Discord IPC opcodes
static constexpr quint8 s_opcodeHandshake = 0;
static constexpr quint8 s_opcodeFrame = 1;
static constexpr quint8 s_opcodeClose = 2;

static constexpr int s_handshakeTimeoutMs = 3000;
static constexpr int s_retryDelayMs = 10000;
static constexpr int s_candidateRetryDelayMs = 150;
static constexpr quint32 s_maxFrameSize = 4 * 1024 * 1024;

DiscordRPC::DiscordRPC(QObject* parent) : QObject(parent)
{
    m_startTimestamp = QDateTime::currentSecsSinceEpoch();
}

void DiscordRPC::start()
{
    if (!APPLICATION->settings()->get("DiscordPresence").toBool()) {
        stop();
        return;
    }

    m_enabled = true;

    // a half open socket from an earlier attempt is of no use to us
    if (m_socket != nullptr && m_socket->state() != QLocalSocket::ConnectedState) {
        killSocket();
    }

    if (m_socket == nullptr) {
        connectToDiscord();
    } else if (m_handshook) {
        if (!m_activityValid) {
            fillMenuActivity();
        }
        sendActivity();
    }
}

void DiscordRPC::stop()
{
    m_enabled = false;
    m_activity = QJsonObject();
    m_activityValid = false;

    if (m_socket != nullptr && m_handshook && m_socket->state() == QLocalSocket::ConnectedState) {
        // tell Discord to drop the presence, then close once the packet has been flushed
        sendActivity();
        m_socket->flush();
        m_socket->disconnectFromServer();
    } else {
        killSocket();
    }
}

void DiscordRPC::setMenuStatus()
{
    fillMenuActivity();
    if (m_handshook) {
        sendActivity();
    }
}

void DiscordRPC::setGameStatus(const QString& instanceName, const QString& gameVersion)
{
    const QString details = gameVersion.isEmpty() ? tr("Playing %1").arg(instanceName)
                                                  : tr("Playing %1 (%2)").arg(instanceName, gameVersion);
    m_activity = buildActivity(details, QStringLiteral("AeroMC"));
    m_activityValid = true;
    if (m_handshook) {
        sendActivity();
    }
}

QStringList DiscordRPC::candidateAddresses() const
{
    QStringList candidates;

#ifdef Q_OS_WIN
    // Discord exposes its IPC as a named pipe, Qt prepends the \\.\pipe\ prefix itself
    for (int i = 0; i < 10; ++i) {
        candidates << QStringLiteral("discord-ipc-%1").arg(i);
    }
#else
    // unix domain socket, its location depends on how Discord was started
    QStringList directories;
    const auto addDirectory = [&directories](const QString& directory) {
        if (!directory.isEmpty() && !directories.contains(directory)) {
            directories << directory;
        }
    };
    if (const QByteArray xdgRuntimeDir = qgetenv("XDG_RUNTIME_DIR"); !xdgRuntimeDir.isEmpty()) {
        addDirectory(QString::fromUtf8(xdgRuntimeDir));
    }
    addDirectory(QDir::tempPath());
    addDirectory(QStringLiteral("/tmp"));

    for (const QString& directory : directories) {
        for (int i = 0; i < 10; ++i) {
            const QString path = directory + QStringLiteral("/discord-ipc-") + QString::number(i);
            if (!candidates.contains(path)) {
                candidates << path;
            }
        }
    }
#endif

    return candidates;
}

void DiscordRPC::connectToDiscord()
{
    if (!m_enabled || m_socket != nullptr) {
        return;
    }

    m_candidates = candidateAddresses();
    m_candidateIndex = 0;
    m_retryPending = false;
    tryNextCandidate();
}

void DiscordRPC::tryNextCandidate()
{
    if (!m_enabled) {
        return;
    }

    if (m_candidateIndex >= m_candidates.size()) {
        // Discord does not seem to be running, give it another try in a while
        scheduleRetry();
        return;
    }

    killSocket();
    m_socket = new QLocalSocket(this);
    connect(m_socket, &QLocalSocket::connected, this, &DiscordRPC::onConnected);
    connect(m_socket, &QLocalSocket::disconnected, this, &DiscordRPC::onDisconnected);
    connect(m_socket, &QLocalSocket::readyRead, this, &DiscordRPC::onReadyRead);
    connect(m_socket, &QLocalSocket::errorOccurred, this, &DiscordRPC::onSocketError);

    const QString server = m_candidates.at(m_candidateIndex);
    qDebug() << "Discord RPC: connecting to" << server;
    m_socket->connectToServer(server);
}

void DiscordRPC::killSocket()
{
    ++m_generation;
    m_readBuffer.clear();
    m_handshook = false;

    if (m_socket != nullptr) {
        QObject::disconnect(m_socket, nullptr, this, nullptr);
        m_socket->abort();
        m_socket->deleteLater();
        m_socket = nullptr;
    }
}

void DiscordRPC::connectionLost()
{
    const bool wasHandshaked = m_handshook;
    killSocket();
    if (wasHandshaked) {
        emit disconnected();
    }
    if (m_enabled) {
        scheduleRetry();
    }
}

void DiscordRPC::scheduleRetry()
{
    if (!m_enabled || m_retryPending) {
        return;
    }
    m_retryPending = true;
    QTimer::singleShot(s_retryDelayMs, this, [this]() {
        m_retryPending = false;
        if (m_enabled && m_socket == nullptr) {
            connectToDiscord();
        }
    });
}

void DiscordRPC::onConnected()
{
    if (sender() != m_socket || m_socket == nullptr) {
        return;
    }

    qDebug() << "Discord RPC: connected to Discord, sending the handshake";
    QJsonObject handshake;
    handshake.insert(QStringLiteral("v"), 1);
    handshake.insert(QStringLiteral("client_id"), QString::fromLatin1(s_clientId));
    writePacket(s_opcodeHandshake, QJsonDocument(handshake).toJson(QJsonDocument::Compact));

    const quint64 generation = m_generation;
    QTimer::singleShot(s_handshakeTimeoutMs, this, [this, generation]() {
        if (generation == m_generation && !m_handshook) {
            qDebug() << "Discord RPC: the handshake timed out";
            connectionLost();
        }
    });
}

void DiscordRPC::onDisconnected()
{
    if (sender() != m_socket || m_socket == nullptr) {
        return;
    }
    connectionLost();
}

void DiscordRPC::onSocketError(QLocalSocket::LocalSocketError socketError)
{
    if (sender() != m_socket || m_socket == nullptr) {
        return;
    }

    if (m_handshook) {
        // we were connected before, treat this as a lost connection
        connectionLost();
        return;
    }

    // the connection attempt failed - try the next address Discord might be listening on
    qDebug() << "Discord RPC: could not connect to Discord:" << static_cast<int>(socketError);
    ++m_candidateIndex;
    killSocket();
    QTimer::singleShot(s_candidateRetryDelayMs, this, [this]() {
        if (m_enabled) {
            tryNextCandidate();
        }
    });
}

void DiscordRPC::onReadyRead()
{
    if (sender() != m_socket || m_socket == nullptr) {
        return;
    }

    m_readBuffer.append(m_socket->readAll());

    const auto byteAt = [this](int index) { return static_cast<quint8>(m_readBuffer.at(index)); };

    // every frame is [opcode: u32 LE][length: u32 LE][json payload]
    while (m_readBuffer.size() >= 8) {
        const quint32 opcode = static_cast<quint32>(byteAt(0)) | (static_cast<quint32>(byteAt(1)) << 8) |
                               (static_cast<quint32>(byteAt(2)) << 16) | (static_cast<quint32>(byteAt(3)) << 24);
        const quint32 length = static_cast<quint32>(byteAt(4)) | (static_cast<quint32>(byteAt(5)) << 8) |
                               (static_cast<quint32>(byteAt(6)) << 16) | (static_cast<quint32>(byteAt(7)) << 24);
        if (length > s_maxFrameSize) {
            qDebug() << "Discord RPC: got a malformed frame, dropping the connection";
            connectionLost();
            return;
        }

        const int frameSize = static_cast<int>(sizeof(quint32)) * 2 + static_cast<int>(length);
        if (m_readBuffer.size() < frameSize) {
            return;  // wait for the rest of the frame
        }

        const QByteArray payload = m_readBuffer.mid(static_cast<int>(sizeof(quint32)) * 2, static_cast<int>(length));
        m_readBuffer.remove(0, frameSize);

        handleFrame(static_cast<quint8>(opcode), payload);
        if (m_socket == nullptr) {
            return;  // handleFrame() dropped the connection
        }
    }
}

void DiscordRPC::handleFrame(quint8 opcode, const QByteArray& payload)
{
    if (opcode == s_opcodeClose) {
        qDebug() << "Discord RPC: Discord closed the connection:" << payload;
        connectionLost();
        return;
    }
    if (opcode != s_opcodeFrame) {
        return;  // hello and ping frames are of no interest to us
    }

    const QJsonObject message = QJsonDocument::fromJson(payload).object();
    const QString event = message.value(QStringLiteral("evt")).toString();
    if (event == QStringLiteral("ERROR")) {
        qDebug() << "Discord RPC:" << message.value(QStringLiteral("data")).toObject().value(QStringLiteral("message")).toString();
        return;
    }
    if (message.value(QStringLiteral("cmd")).toString() != QStringLiteral("DISPATCH") || event != QStringLiteral("READY")) {
        return;
    }

    qDebug() << "Discord RPC: handshake succeeded, publishing presence";
    m_handshook = true;
    if (!m_activityValid) {
        fillMenuActivity();
    }
    sendActivity();
    emit connected();
}

void DiscordRPC::fillMenuActivity()
{
    m_activity = buildActivity(tr("In the main menu"), QStringLiteral("AeroMC"));
    m_activityValid = true;
}

void DiscordRPC::sendActivity()
{
    if (!m_handshook) {
        return;
    }

    QJsonObject args;
    args.insert(QStringLiteral("pid"), QJsonValue(static_cast<qint64>(QCoreApplication::applicationPid())));
    args.insert(QStringLiteral("activity"), m_activityValid ? QJsonValue(m_activity) : QJsonValue(QJsonValue::Null));

    QJsonObject command;
    command.insert(QStringLiteral("cmd"), QStringLiteral("SET_ACTIVITY"));
    command.insert(QStringLiteral("args"), args);
    command.insert(QStringLiteral("nonce"), QUuid::createUuid().toString(QUuid::WithoutBraces));

    writePacket(s_opcodeFrame, QJsonDocument(command).toJson(QJsonDocument::Compact));
}

void DiscordRPC::writePacket(quint8 opcode, const QByteArray& payload)
{
    if (m_socket == nullptr || m_socket->state() != QLocalSocket::ConnectedState) {
        return;
    }

    QByteArray packet;
    packet.reserve(payload.size() + 8);
    const quint32 op = static_cast<quint32>(opcode);
    const quint32 length = static_cast<quint32>(payload.size());
    packet.append(static_cast<char>(op & 0xFFu));
    packet.append(static_cast<char>((op >> 8) & 0xFFu));
    packet.append(static_cast<char>((op >> 16) & 0xFFu));
    packet.append(static_cast<char>((op >> 24) & 0xFFu));
    packet.append(static_cast<char>(length & 0xFFu));
    packet.append(static_cast<char>((length >> 8) & 0xFFu));
    packet.append(static_cast<char>((length >> 16) & 0xFFu));
    packet.append(static_cast<char>((length >> 24) & 0xFFu));
    packet.append(payload);

    m_socket->write(packet);
    m_socket->flush();
}

QJsonObject DiscordRPC::buildActivity(const QString& details, const QString& state) const
{
    // Discord rejects activities whose text is longer than 128 characters, cut them down without
    // splitting a surrogate pair
    const auto clip = [](const QString& text) {
        constexpr int maxLength = 128;
        if (text.size() <= maxLength) {
            return text;
        }
        QString result = text.left(maxLength);
        if (!result.isEmpty() && result.at(result.size() - 1).isHighSurrogate()) {
            result.chop(1);
        }
        return result;
    };

    QJsonObject activity;
    activity.insert(QStringLiteral("details"), clip(details));
    if (!state.isEmpty()) {
        activity.insert(QStringLiteral("state"), clip(state));
    }

    QJsonObject assets;
    assets.insert(QStringLiteral("large_image"), QString::fromLatin1(s_largeImageKey));
    assets.insert(QStringLiteral("large_text"), tr("AeroMC - Minecraft Launcher"));
    activity.insert(QStringLiteral("assets"), assets);

    // the session started when the launcher was started, it is kept across menu <-> game switches
    QJsonObject timestamps;
    timestamps.insert(QStringLiteral("start"), m_startTimestamp);
    activity.insert(QStringLiteral("timestamps"), timestamps);

    return activity;
}
