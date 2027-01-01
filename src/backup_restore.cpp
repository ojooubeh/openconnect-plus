/*
 * Copyright (C) 2027 OpenConnect+ Project
 *
 * This file is part of OpenConnect+.
 *
 * OpenConnect+ is free software: you can redistribute it and/or modify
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
#include "backup_restore.h"
#include "OcSettings.h"
#include "cryptdata.h"
#include <QCheckBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFile>
#include <QSaveFile>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSignalBlocker>
#include <QVBoxLayout>
#include <QDataStream>
#include <QIODevice>
#include <QSet>
#include <QVariantMap>
#include <algorithm>
#include <gnutls/crypto.h>
#include <gnutls/gnutls.h>

namespace {
constexpr int KdfIterations = 600000;
constexpr int SaltSize = 16;
constexpr int NonceSize = 12;
constexpr int TagSize = 16;
const QByteArray Magic("OCPFSB1", 7);

bool deriveKey(const QString& passphrase, const QByteArray& salt, QByteArray& key)
{
    QByteArray pass = passphrase.toUtf8();
    key.resize(32);
    gnutls_datum_t p{reinterpret_cast<unsigned char*>(pass.data()), static_cast<unsigned int>(pass.size())};
    gnutls_datum_t s{reinterpret_cast<unsigned char*>(const_cast<char*>(salt.constData())), static_cast<unsigned int>(salt.size())};
    gnutls_datum_t out{reinterpret_cast<unsigned char*>(key.data()), static_cast<unsigned int>(key.size())};
    return gnutls_pbkdf2(GNUTLS_MAC_SHA256, &p, &s, KdfIterations, out.data, out.size) >= 0;
}

bool encryptPayload(const QByteArray& plain, const QString& passphrase, QByteArray& fileData)
{
    QByteArray salt(SaltSize, Qt::Uninitialized), nonce(NonceSize, Qt::Uninitialized), key;
    if (gnutls_rnd(GNUTLS_RND_RANDOM, salt.data(), salt.size()) < 0 ||
        gnutls_rnd(GNUTLS_RND_RANDOM, nonce.data(), nonce.size()) < 0 ||
        !deriveKey(passphrase, salt, key))
        return false;
    gnutls_datum_t kd{reinterpret_cast<unsigned char*>(key.data()), static_cast<unsigned int>(key.size())};
    gnutls_aead_cipher_hd_t handle;
    if (gnutls_aead_cipher_init(&handle, GNUTLS_CIPHER_AES_256_GCM, &kd) < 0)
        return false;
    QByteArray cipher(plain.size() + TagSize, Qt::Uninitialized);
    size_t cipherSize = static_cast<size_t>(cipher.size());
    const int rc = gnutls_aead_cipher_encrypt(handle, nonce.constData(), nonce.size(),
        Magic.constData(), Magic.size(), TagSize, plain.constData(), plain.size(), cipher.data(), &cipherSize);
    gnutls_aead_cipher_deinit(handle);
    cipher.resize(static_cast<qsizetype>(cipherSize));
    key.fill('\0');
    if (rc < 0) return false;
    fileData = Magic + salt + nonce + cipher;
    return true;
}

bool decryptPayload(const QByteArray& fileData, const QString& passphrase, QByteArray& plain)
{
    const int header = Magic.size() + SaltSize + NonceSize;
    if (fileData.size() < header + TagSize || !fileData.startsWith(Magic))
        return false;
    const QByteArray salt = fileData.mid(Magic.size(), SaltSize);
    const QByteArray nonce = fileData.mid(Magic.size() + SaltSize, NonceSize);
    const QByteArray cipher = fileData.mid(header);
    QByteArray key;
    if (!deriveKey(passphrase, salt, key)) return false;
    gnutls_datum_t kd{reinterpret_cast<unsigned char*>(key.data()), static_cast<unsigned int>(key.size())};
    gnutls_aead_cipher_hd_t handle;
    if (gnutls_aead_cipher_init(&handle, GNUTLS_CIPHER_AES_256_GCM, &kd) < 0) return false;
    plain.resize(cipher.size() - TagSize);
    size_t plainSize = static_cast<size_t>(plain.size());
    const int rc = gnutls_aead_cipher_decrypt(handle, nonce.constData(), nonce.size(),
        Magic.constData(), Magic.size(), TagSize, cipher.constData(), cipher.size(), plain.data(), &plainSize);
    gnutls_aead_cipher_deinit(handle);
    if (rc >= 0) plain.resize(static_cast<qsizetype>(plainSize));
    key.fill('\0');
    if (rc < 0) { plain.fill('\0'); plain.clear(); return false; }
    return true;
}

QVariantMap collectProfile(const QString& group, bool includeUsername, bool includePassword, bool* secretsOk)
{
    OcSettings settings;
    settings.beginGroup(group);
    QVariantMap values;
    const QString gateway = settings.value("server", group.mid(QStringLiteral("server:").size())).toString();
    for (const QString& key : settings.childKeys())
        values.insert(key, settings.value(key));
    settings.endGroup();

    for (const QString& secretKey : {QStringLiteral("client-key"), QStringLiteral("token-str")}) {
        if (!values.contains(secretKey)) continue;
        QString decoded;
        QString context = gateway;
        if (!CryptData::decode(context, values.value(secretKey).toByteArray(), decoded)) {
            *secretsOk = false;
            return {};
        }
        values[secretKey] = decoded;
    }
    if (includePassword && values.contains(QStringLiteral("password"))) {
        QString decoded;
        QString context = gateway;
        if (!CryptData::decode(context, values.value(QStringLiteral("password")).toByteArray(), decoded)) {
            *secretsOk = false;
            return {};
        }
        values[QStringLiteral("password")] = decoded;
    }
    if (!includeUsername) values.remove("username");
    if (!includePassword) {
        values.remove("password");
        // Keep the auth group: it is a profile setting, not a credential.
        values["batch"] = false;
    }
    QVariantMap profile;
    profile.insert("group", group);
    profile.insert("values", values);
    return profile;
}

bool restoreProfiles(const QVariantList& profiles, bool overwrite, QString& report)
{
    OcSettings settings;
    int restored = 0, skipped = 0;
    for (const QVariant& item : profiles) {
        const QVariantMap profile = item.toMap();
        const QString group = profile.value("group").toString();
        const QVariantMap values = profile.value("values").toMap();
        if (!group.startsWith("server:") || group.size() <= 7) continue;
        settings.beginGroup(group);
        const bool exists = !settings.childKeys().isEmpty();
        settings.endGroup();
        if (exists && !overwrite) { ++skipped; continue; }

        QVariantMap localValues = values;
        const QString gateway = values.value("server", group.mid(7)).toString();
        for (const QString& secretKey : {QStringLiteral("password"), QStringLiteral("client-key"), QStringLiteral("token-str")}) {
            if (!localValues.contains(secretKey)) continue;
            QString context = gateway;
            localValues[secretKey] = CryptData::encode(context, localValues.value(secretKey).toString());
        }
        settings.beginGroup(group);
        if (overwrite) settings.remove(QString());
        for (auto it = localValues.cbegin(); it != localValues.cend(); ++it)
            settings.setValue(it.key(), it.value());
        settings.endGroup();
        ++restored;
    }
    report = QObject::tr("Restored: %1\nSkipped existing: %2").arg(restored).arg(skipped);
    return restored > 0;
}
}

bool BackupRestore::exportProfiles(QWidget* parent)
{
    OcSettings settings;
    QStringList groups;
    for (const QString& group : settings.childGroups())
        if (group.startsWith("server:")) groups << group;
    if (groups.isEmpty()) {
        QMessageBox::information(parent, QObject::tr("Backup profiles"), QObject::tr("No profiles were found."));
        return false;
    }

    QDialog options(parent);
    options.setWindowTitle(QObject::tr("Backup profiles"));
    auto* layout = new QVBoxLayout(&options);
    auto* intro = new QLabel(QObject::tr("Choose which profiles to include. Connection settings are always included, including server, port, PFS and other profile options."));
    intro->setWordWrap(true);
    layout->addWidget(intro);

    auto* selectAll = new QCheckBox(QObject::tr("Select all profiles"));
    selectAll->setChecked(true);
    layout->addWidget(selectAll);
    QList<QCheckBox*> profileChecks;
    for (const QString& group : groups) {
        auto* check = new QCheckBox(group.mid(QStringLiteral("server:").size()));
        check->setChecked(true);
        check->setProperty("profileGroup", group);
        layout->addWidget(check);
        profileChecks.append(check);
    }
    QObject::connect(selectAll, &QCheckBox::toggled, [&profileChecks](bool checked) {
        for (QCheckBox* check : profileChecks) check->setChecked(checked);
    });
    for (QCheckBox* check : profileChecks) {
        QObject::connect(check, &QCheckBox::toggled, [selectAll, &profileChecks]() {
            const bool allChecked = std::all_of(profileChecks.cbegin(), profileChecks.cend(),
                [](QCheckBox* item) { return item->isChecked(); });
            const QSignalBlocker blocker(selectAll);
            selectAll->setChecked(allChecked);
        });
    }

    auto* username = new QCheckBox(QObject::tr("Include username"));
    auto* password = new QCheckBox(QObject::tr("Include saved password"));
    password->setEnabled(false);
    auto* warning = new QLabel(QObject::tr("SECURITY WARNING: It is safer not to include the saved password. Client private keys and OTP secrets may still be included when a profile needs them. Protect both the backup file and its passphrase."));
    warning->setWordWrap(true);
    warning->setStyleSheet("QLabel { color: #d32f2f; font-weight: 600; }");
    layout->addWidget(username);
    layout->addWidget(password);
    layout->addWidget(warning);
    QObject::connect(username, &QCheckBox::toggled, password, &QWidget::setEnabled);
    QObject::connect(username, &QCheckBox::toggled, [password](bool checked) { if (!checked) password->setChecked(false); });
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addWidget(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &options, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &options, &QDialog::reject);
    if (options.exec() != QDialog::Accepted) return false;

    bool ok = false;
    const QString pass1 = QInputDialog::getText(parent, QObject::tr("Encrypt backup"),
        QObject::tr("Create a backup passphrase (minimum 8 characters; 12+ recommended):"), QLineEdit::Password, {}, &ok);
    if (!ok) return false;
    if (pass1.size() < 8) {
        QMessageBox::warning(parent, QObject::tr("Weak passphrase"), QObject::tr("Use at least 8 characters. A longer passphrase is recommended."));
        return false;
    }
    const QString pass2 = QInputDialog::getText(parent, QObject::tr("Confirm passphrase"),
        QObject::tr("Re-enter the backup passphrase:"), QLineEdit::Password, {}, &ok);
    if (!ok || pass1 != pass2) {
        QMessageBox::warning(parent, QObject::tr("Passphrase mismatch"), QObject::tr("The passphrases do not match."));
        return false;
    }

    QStringList selectedGroups;
    for (QCheckBox* check : profileChecks)
        if (check->isChecked()) selectedGroups << check->property("profileGroup").toString();
    if (selectedGroups.isEmpty()) {
        QMessageBox::warning(parent, QObject::tr("Backup profiles"), QObject::tr("Select at least one profile to back up."));
        return false;
    }

    QVariantList profiles;
    bool secretsOk = true;
    for (const QString& group : selectedGroups) {
        profiles << collectProfile(group, username->isChecked(), password->isChecked(), &secretsOk);
        if (!secretsOk) {
            QMessageBox::critical(parent, QObject::tr("Backup failed"), QObject::tr("A saved credential or private key could not be decoded. No backup was written."));
            return false;
        }
    }
    QByteArray plain;
    QDataStream stream(&plain, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_6_0);
    stream << profiles;
    if (stream.status() != QDataStream::Ok) return false;

    QByteArray encrypted;
    if (!encryptPayload(plain, pass1, encrypted)) {
        QMessageBox::critical(parent, QObject::tr("Backup failed"), QObject::tr("Could not encrypt the backup."));
        return false;
    }
    plain.fill('\0');
    const QString path = QFileDialog::getSaveFileName(parent, QObject::tr("Save profile backup"),
        QDir::homePath() + "/OpenConnect-profiles.ocbackup", QObject::tr("OpenConnect backup (*.ocbackup)"));
    if (path.isEmpty()) return false;
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(encrypted) != encrypted.size() || !file.commit()) {
        QMessageBox::critical(parent, QObject::tr("Backup failed"), QObject::tr("Could not write the backup file."));
        return false;
    }
    QMessageBox::information(parent, QObject::tr("Backup complete"),
        QObject::tr("%1 profiles backed up. The file is encrypted. Keep the passphrase safe; it cannot be recovered.").arg(profiles.size()));
    return true;
}

bool BackupRestore::importProfiles(QWidget* parent)
{
    const QString path = QFileDialog::getOpenFileName(parent, QObject::tr("Restore profiles"),
        QDir::homePath(), QObject::tr("OpenConnect backup (*.ocbackup)"));
    if (path.isEmpty()) return false;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly) || file.size() > 64 * 1024 * 1024) {
        QMessageBox::warning(parent, QObject::tr("Restore failed"), QObject::tr("The backup file could not be opened or is too large."));
        return false;
    }
    const QByteArray encrypted = file.readAll();
    bool ok = false;
    const QString pass = QInputDialog::getText(parent, QObject::tr("Unlock backup"),
        QObject::tr("Enter the backup passphrase:"), QLineEdit::Password, {}, &ok);
    if (!ok) return false;
    QByteArray plain;
    if (!decryptPayload(encrypted, pass, plain)) {
        QMessageBox::critical(parent, QObject::tr("Restore failed"), QObject::tr("The passphrase is incorrect or the backup is damaged."));
        return false;
    }
    QVariantList profiles;
    QDataStream stream(&plain, QIODevice::ReadOnly);
    stream.setVersion(QDataStream::Qt_6_0);
    stream >> profiles;
    plain.fill('\0');
    if (stream.status() != QDataStream::Ok || profiles.isEmpty()) {
        QMessageBox::critical(parent, QObject::tr("Restore failed"), QObject::tr("The backup contents are invalid."));
        return false;
    }
    QStringList names;
    for (const QVariant& p : profiles) names << p.toMap().value("group").toString().mid(7);
    const auto preview = QMessageBox::question(parent, QObject::tr("Confirm restore"),
        QObject::tr("The backup contains %1 profile(s):\n\n%2\n\nContinue to restore?").arg(names.size()).arg(names.join("\n")),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (preview != QMessageBox::Yes) return false;

    QMessageBox conflict(parent);
    conflict.setWindowTitle(QObject::tr("Existing profiles"));
    conflict.setText(QObject::tr("If a profile with the same name already exists, how should it be handled?"));
    auto* overwriteButton = conflict.addButton(QObject::tr("Replace existing"), QMessageBox::DestructiveRole);
    auto* skipButton = conflict.addButton(QObject::tr("Keep existing"), QMessageBox::AcceptRole);
    conflict.addButton(QMessageBox::Cancel);
    conflict.exec();
    if (conflict.clickedButton() != overwriteButton && conflict.clickedButton() != skipButton) return false;
    QString report;
    restoreProfiles(profiles, conflict.clickedButton() == overwriteButton, report);
    QMessageBox::information(parent, QObject::tr("Restore complete"), report);
    return true;
}
