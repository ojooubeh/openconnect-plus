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
#pragma once

#include <QApplication>
#include <QInputDialog>
#include <QMessageBox>

// Input dialogs are requested by the VPN worker thread but executed on the GUI thread.
class MyInputDialog {
public:
    MyInputDialog(QWidget* w, QString title, QString short_desc, QStringList list);
    MyInputDialog(QWidget* w, QString title, QString short_desc, QLineEdit::EchoMode type);
    ~MyInputDialog();

    void show();
    void set_banner(QString banner, QString message);
    bool result(QString& text, bool* remember_password = nullptr);

private:
    QWidget* w;
    QString title;
    QString short_desc;
    QStringList list;
    QString banner;
    QString message;
    bool have_list;
    QLineEdit::EchoMode type;
};
