/*
 * Copyright (C) 2014 Red Hat
 *
 * This file is part of openconnect-gui.
 *
 * openconnect-gui is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */
#include "MyInputDialog.h"
MyInputDialog::~MyInputDialog() = default;

#include <QMetaObject>
#include <QDialog>
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QCheckBox>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QThread>
#include <utility>

MyInputDialog::MyInputDialog(QWidget* w, QString title, QString short_desc, QStringList list)
    : w(w), title(std::move(title)), short_desc(std::move(short_desc)), list(std::move(list)),
      have_list(true), type(QLineEdit::Normal)
{
}

MyInputDialog::MyInputDialog(QWidget* w, QString title, QString short_desc, QLineEdit::EchoMode type)
    : w(w), title(std::move(title)), short_desc(std::move(short_desc)),
      have_list(false), type(type)
{
}

void MyInputDialog::show()
{
    // Kept for source compatibility; the dialog is shown synchronously in result().
}

void MyInputDialog::set_banner(QString banner, QString message)
{
    this->banner = banner.trimmed();
    this->message = message.trimmed();
}

bool MyInputDialog::result(QString& text, bool* remember_password)
{
    bool accepted = false;
    QString value;

    auto displayDialog = [this, &accepted, &value, remember_password]() {
        QString prompt;
        if (!banner.isEmpty())
            prompt += banner + QLatin1String("<br><br>");
        if (!message.isEmpty())
            prompt += message + QLatin1String("<br><br>");
        prompt += short_desc;

        if (have_list) {
            value = QInputDialog::getItem(w, title, prompt, list, 0, false, &accepted);
        } else if (type == QLineEdit::Password && remember_password != nullptr) {
            QDialog passwordDialog(w);
            passwordDialog.setWindowTitle(title);
            passwordDialog.setWindowModality(Qt::WindowModal);
            auto* layout = new QVBoxLayout(&passwordDialog);
            auto* promptLabel = new QLabel(prompt, &passwordDialog);
            promptLabel->setTextFormat(Qt::RichText);
            promptLabel->setWordWrap(true);
            layout->addWidget(promptLabel);
            auto* passwordEdit = new QLineEdit(&passwordDialog);
            passwordEdit->setEchoMode(QLineEdit::Password);
            passwordEdit->setMinimumWidth(300);
            layout->addWidget(passwordEdit);
            auto* rememberBox = new QCheckBox(
                QObject::tr("Remember password on this device"), &passwordDialog);
            rememberBox->setChecked(false);
            layout->addWidget(rememberBox);
            auto* buttons = new QDialogButtonBox(
                QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &passwordDialog);
            layout->addWidget(buttons);
            QObject::connect(buttons, &QDialogButtonBox::accepted,
                &passwordDialog, &QDialog::accept);
            QObject::connect(buttons, &QDialogButtonBox::rejected,
                &passwordDialog, &QDialog::reject);
            buttons->button(QDialogButtonBox::Ok)->setDefault(true);
            accepted = (passwordDialog.exec() == QDialog::Accepted);
            if (accepted) {
                value = passwordEdit->text();
                *remember_password = rememberBox->isChecked();
            }
        } else {
            value = QInputDialog::getText(w, title, prompt, type, QString(), &accepted);
        }
    };

    if (QApplication::instance() == nullptr)
        return false;

    if (QThread::currentThread() == QApplication::instance()->thread()) {
        displayDialog();
    } else if (!QMetaObject::invokeMethod(QApplication::instance(), displayDialog,
                   Qt::BlockingQueuedConnection)) {
        return false;
    }

    text = value;
    return accepted;
}
