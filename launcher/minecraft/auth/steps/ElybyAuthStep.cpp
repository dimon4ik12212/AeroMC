#include "ElybyAuthStep.h"

#include <QDateTime>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUuid>
#include <QUrl>

#include "Application.h"
#include "Logging.h"
#include "net/NetUtils.h"
#include "net/RawHeaderProxy.h"
#include "net/Request.h"

namespace {
// The Ely.by API follows the Yggdrasil API used by authlib-injector, see https://docs.ely.by/
// AeroMC: official Ely.by Yggdrasil authentication server
const char* s_authenticateUrl = "https://authserver.ely.by/auth/authenticate";
const char* s_refreshUrl = "https://authserver.ely.by/auth/refresh";
}  // namespace

ElybyAuthStep::ElybyAuthStep(AccountData* data, bool refresh) : AuthStep(data), m_refresh(refresh) {}

QString ElybyAuthStep::describe()
{
    return tr("Authenticating with Ely.by");
}

void ElybyAuthStep::perform()
{
    const bool refreshing = m_refresh && !m_data->yggdrasilToken.token.isEmpty();

    QJsonObject body;
    if (refreshing) {
        body["accessToken"] = m_data->yggdrasilToken.token;
        body["clientToken"] = m_data->yggdrasilToken.extra["clientToken"].toString();
    } else {
        if (m_data->elybyLogin.isEmpty() || m_data->elybyPassword.isEmpty()) {
            emit finished(AccountTaskState::STATE_FAILED_HARD, tr("No Ely.by login and password are set for this account."));
            return;
        }
        QString clientToken = m_data->yggdrasilToken.extra["clientToken"].toString();
        if (clientToken.isEmpty()) {
            clientToken = QUuid::createUuid().toString(QUuid::Id128);
            m_data->yggdrasilToken.extra["clientToken"] = clientToken;
        }
        body["username"] = m_data->elybyLogin;
        body["password"] = m_data->elybyPassword;
        body["clientToken"] = clientToken;
        body["requestUser"] = true;
    }

    const auto headers = QList<Net::HeaderPair>{
        { "Content-Type", "application/json" },
        { "Accept", "application/json" },
    };

    const QUrl url(refreshing ? s_refreshUrl : s_authenticateUrl);
    auto [request, response] = Net::Request::makeByteArray(url, QJsonDocument(body).toJson(QJsonDocument::Compact));
    m_request = request;
    m_request->addHeaderProxy(std::make_unique<Net::RawHeaderProxy>(headers));
    m_request->enableAutoRetry(true);

    m_task.reset(new NetJob("ElybyAuthStep", APPLICATION->network()));
    m_task->setAskRetry(false);
    m_task->addNetAction(m_request);

    connect(m_task.get(), &Task::finished, this, [this, response] { onRequestDone(response); });

    m_task->start();
    qDebug() << "Authenticating with Ely.by...";
}

void ElybyAuthStep::onRequestDone(QByteArray* response)
{
    qCDebug(authCredentials()) << *response;

    const QJsonObject reply = QJsonDocument::fromJson(*response).object();
    // the API reports problems as {"error": ..., "errorMessage": ..., "cause": ...}
    QString apiError = reply.value("errorMessage").toString();
    if (apiError.isEmpty()) {
        apiError = reply.value("error").toString();
    }

    if (m_request->error() != QNetworkReply::NoError) {
        qWarning() << "Reply error:" << m_request->error();
        const QString reason = apiError.isEmpty() ? m_request->errorString() : apiError;
        if (Net::isApplicationError(m_request->error()) && !Net::isServerError(m_request->error())) {
            emit finished(AccountTaskState::STATE_FAILED_SOFT, tr("Failed to authenticate with Ely.by: %1").arg(reason));
        } else {
            m_data->networkError = m_request->error();
            emit finished(AccountTaskState::STATE_OFFLINE, tr("Failed to authenticate with Ely.by: %1").arg(reason));
        }
        return;
    }

    const QString accessToken = reply.value("accessToken").toString();
    if (accessToken.isEmpty()) {
        const QString reason = apiError.isEmpty() ? tr("unknown error") : apiError;
        emit finished(AccountTaskState::STATE_FAILED_HARD, tr("Ely.by did not return an access token: %1").arg(reason));
        return;
    }

    QJsonObject profile = reply.value("selectedProfile").toObject();
    if (profile.isEmpty()) {
        const auto profiles = reply.value("availableProfiles").toArray();
        if (!profiles.isEmpty()) {
            profile = profiles.first().toObject();
        }
    }
    const QString profileId = profile.value("id").toString();
    const QString profileName = profile.value("name").toString();
    if (profileId.isEmpty() || profileName.isEmpty()) {
        emit finished(AccountTaskState::STATE_FAILED_HARD, tr("The Ely.by account has no Minecraft profile."));
        return;
    }

    m_data->yggdrasilToken.token = accessToken;
    if (const QString clientToken = reply.value("clientToken").toString(); !clientToken.isEmpty()) {
        m_data->yggdrasilToken.extra["clientToken"] = clientToken;
    }
    m_data->yggdrasilToken.issueInstant = QDateTime::currentDateTimeUtc();
    m_data->yggdrasilToken.notAfter = QDateTime();
    m_data->yggdrasilToken.validity = Validity::Assumed;

    m_data->minecraftProfile.id = profileId;
    m_data->minecraftProfile.name = profileName;
    m_data->minecraftProfile.validity = Validity::Assumed;

    // Ely.by profiles are played like owned ones, the game itself is authorized by authlib-injector
    m_data->minecraftEntitlement.ownsMinecraft = true;
    m_data->minecraftEntitlement.canPlayMinecraft = true;
    m_data->minecraftEntitlement.validity = Validity::Assumed;

    emit finished(AccountTaskState::STATE_WORKING, tr("Authenticated with Ely.by"));
}
