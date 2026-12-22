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
#include "VersionPlaytimeManager.h"

#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>

#include "Application.h"
#include "BaseInstance.h"
#include "FileSystem.h"
#include "Json.h"
#include "minecraft/MinecraftInstance.h"
#include "minecraft/PackProfile.h"

namespace {

/** The Minecraft version an instance runs, empty when it cannot be determined. */
QString minecraftVersionOf(const BaseInstance* instance)
{
    const auto* mcInstance = dynamic_cast<const MinecraftInstance*>(instance);
    if (mcInstance == nullptr) {
        return {};
    }
    const auto* profile = mcInstance->getPackProfile();
    if (profile == nullptr) {
        return {};
    }
    return profile->getComponentVersion(QStringLiteral("net.minecraft"));
}

}  // namespace

VersionPlaytimeManager::VersionPlaytimeManager(QObject* parent) : QObject(parent) {}

void VersionPlaytimeManager::recordSession(BaseInstance* instance, qint64 seconds)
{
    if (instance == nullptr || seconds <= 0) {
        return;
    }

    const QString version = minecraftVersionOf(instance);
    if (version.isEmpty()) {
        return;
    }

    load();
    m_playTimes.insert(version, m_playTimes.value(version, 0) + seconds);
    save();
}

QMap<QString, qint64> VersionPlaytimeManager::playTimes() const
{
    load();
    return m_playTimes;
}

qint64 VersionPlaytimeManager::totalPlayTime() const
{
    qint64 total = 0;
    for (qint64 seconds : playTimes()) {
        total += seconds;
    }
    return total;
}

void VersionPlaytimeManager::load() const
{
    if (m_loaded) {
        return;
    }
    m_loaded = true;
    m_playTimes.clear();

    const auto data = FS::read(filePath());
    if (!data) {
        // no file yet, nothing to restore
        return;
    }

    QJsonParseError error;
    const auto doc = QJsonDocument::fromJson(data.value(), &error);
    if (error.error != QJsonParseError::NoError || !doc.isObject()) {
        qWarning() << "Failed to parse version playtime file:" << error.errorString();
        return;
    }

    const QJsonObject object = doc.object();
    for (auto it = object.constBegin(); it != object.constEnd(); ++it) {
        const qint64 seconds = static_cast<qint64>(it.value().toDouble());
        if (seconds > 0) {
            m_playTimes.insert(it.key(), seconds);
        }
    }
}

void VersionPlaytimeManager::save() const
{
    QJsonObject object;
    for (auto it = m_playTimes.constBegin(); it != m_playTimes.constEnd(); ++it) {
        object.insert(it.key(), static_cast<double>(it.value()));
    }

    const auto result = Json::write(object, filePath());
    if (!result) {
        qWarning() << "Failed to write version playtime file:" << result.error();
    }
}

QString VersionPlaytimeManager::filePath() const
{
    return FS::PathCombine(APPLICATION->dataRoot(), QStringLiteral("version_playtime.json"));
}
