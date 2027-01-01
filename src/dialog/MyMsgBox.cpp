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
#include "MyMsgBox.h"
MyMsgBox::~MyMsgBox() = default;

#include <QMetaObject>
#include <QThread>
#include <QPushButton>
#include <utility>

MyMsgBox::MyMsgBox(QWidget* w, QString t1, QString t2, QString oktxt)
    : w(w), t1(std::move(t1)), t2(std::move(t2)), oktxt(std::move(oktxt))
{
}

void MyMsgBox::show()
{
    // The modal dialog is executed synchronously by result().
}

bool MyMsgBox::result()
{
    bool accepted = false;
    auto displayDialog = [this, &accepted]() {
        QMessageBox msgBox(w);
        msgBox.setText(t1);
        msgBox.setInformativeText(t2);
        msgBox.setStandardButtons(QMessageBox::Cancel | QMessageBox::Ok);
        msgBox.setDefaultButton(QMessageBox::Cancel);
        QPushButton* acceptButton = msgBox.addButton(oktxt, QMessageBox::ApplyRole);
        const int result = msgBox.exec();
        accepted = (result == QMessageBox::Ok || msgBox.clickedButton() == acceptButton);
    };

    auto* app = QApplication::instance();
    if (!app)
        return false;

    if (QThread::currentThread() == app->thread())
        displayDialog();
    else if (!QMetaObject::invokeMethod(app, displayDialog, Qt::BlockingQueuedConnection))
        return false;

    return accepted;
}
