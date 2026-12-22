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
#include "ElybyLoginDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

ElybyLoginDialog::ElybyLoginDialog(QWidget* parent) : QDialog(parent)
{
    setWindowTitle(tr("Add Ely.by account"));
    setMinimumWidth(380);

    auto* explanation = new QLabel(tr("Enter the login (or email) and the password of your Ely.by account.\n"
                                      "The password is kept in memory only and is used to get an access token."),
                                   this);
    explanation->setWordWrap(true);

    m_loginEdit = new QLineEdit(this);
    m_loginEdit->setClearButtonEnabled(true);
    m_loginEdit->setPlaceholderText(tr("login or email"));

    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setClearButtonEnabled(true);
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setPlaceholderText(tr("password"));

    auto* form = new QFormLayout();
    form->addRow(tr("&Login:"), m_loginEdit);
    form->addRow(tr("&Password:"), m_passwordEdit);

    auto* siteLink = new QLabel(QStringLiteral("<a href=\"https://ely.by\">https://ely.by</a>"), this);
    siteLink->setOpenExternalLinks(true);

    auto* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    const auto updateButtons = [buttonBox, this] {
        buttonBox->button(QDialogButtonBox::Ok)->setEnabled(!m_loginEdit->text().trimmed().isEmpty() && !m_passwordEdit->text().isEmpty());
    };
    connect(m_loginEdit, &QLineEdit::textChanged, this, updateButtons);
    connect(m_passwordEdit, &QLineEdit::textChanged, this, updateButtons);
    updateButtons();

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(explanation);
    layout->addLayout(form);
    layout->addWidget(siteLink);
    layout->addWidget(buttonBox);
}

QString ElybyLoginDialog::login() const
{
    return m_loginEdit->text().trimmed();
}

QString ElybyLoginDialog::password() const
{
    return m_passwordEdit->text();
}

void ElybyLoginDialog::setLogin(const QString& login)
{
    m_loginEdit->setText(login);
}
