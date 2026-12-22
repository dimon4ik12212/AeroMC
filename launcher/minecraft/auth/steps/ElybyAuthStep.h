#pragma once
#include <QObject>

#include "minecraft/auth/AuthStep.h"
#include "net/NetJob.h"
#include "net/Request.h"

/**
 * Authenticates an Ely.by account against the Ely.by Yggdrasil API.
 *
 * Either exchanges the stored tokens for fresh ones (refresh) or logs in with the Ely.by login and
 * password kept in the account data. The result is written into the access token, the client token
 * and the Minecraft profile of the account.
 */
class ElybyAuthStep : public AuthStep {
    Q_OBJECT

   public:
    ElybyAuthStep(AccountData* data, bool refresh);
    virtual ~ElybyAuthStep() noexcept = default;

    void perform() override;

    QString describe() override;

   private slots:
    void onRequestDone(QByteArray* response);

   private:
    bool m_refresh = false;

    Net::Request::Ptr m_request;
    NetJob::Ptr m_task;
};
