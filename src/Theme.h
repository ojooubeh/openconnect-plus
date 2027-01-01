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
#pragma once

#include <QApplication>
#include <QColor>
#include <QPalette>
#include <QStyle>
#include <QStyleFactory>
#include <QStyleHints>
#include <QSettings>
#include <QString>
#include <QWidget>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <dwmapi.h>

struct OpenConnectDwmThemeContext { BOOL dark; DWORD processId; };

inline void setOpenConnectDwmTheme(HWND hwnd, BOOL dark)
{
    // DWMWA_USE_IMMERSIVE_DARK_MODE: 20 on current Windows 11, 19 on older builds.
    HRESULT result = DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
    if (FAILED(result))
        DwmSetWindowAttribute(hwnd, 19, &dark, sizeof(dark));
}

inline BOOL CALLBACK applyOpenConnectDwmThemeToProcessWindows(HWND hwnd, LPARAM parameter)
{
    auto* context = reinterpret_cast<OpenConnectDwmThemeContext*>(parameter);
    DWORD windowProcessId = 0;
    GetWindowThreadProcessId(hwnd, &windowProcessId);
    if (windowProcessId == context->processId)
        setOpenConnectDwmTheme(hwnd, context->dark);
    return TRUE;
}
#endif

inline void setOpenConnectDarkPalette(QApplication& app)
{
    QPalette palette = app.style()->standardPalette();
    const QPalette::ColorGroup groups[] = { QPalette::Active, QPalette::Inactive };
    for (QPalette::ColorGroup group : groups) {
        palette.setColor(group, QPalette::Window, QColor("#202124"));
        palette.setColor(group, QPalette::WindowText, QColor("#e8eaed"));
        palette.setColor(group, QPalette::Base, QColor("#17181a"));
        palette.setColor(group, QPalette::AlternateBase, QColor("#25272b"));
        palette.setColor(group, QPalette::ToolTipBase, QColor("#25272b"));
        palette.setColor(group, QPalette::ToolTipText, QColor("#e8eaed"));
        palette.setColor(group, QPalette::Text, QColor("#e8eaed"));
        palette.setColor(group, QPalette::Button, QColor("#2b2d31"));
        palette.setColor(group, QPalette::ButtonText, QColor("#e8eaed"));
        palette.setColor(group, QPalette::BrightText, QColor("#ffffff"));
        palette.setColor(group, QPalette::Link, QColor("#8ab4f8"));
        palette.setColor(group, QPalette::Highlight, QColor("#3d78b5"));
        palette.setColor(group, QPalette::HighlightedText, QColor("#ffffff"));
        palette.setColor(group, QPalette::Light, QColor("#41444a"));
        palette.setColor(group, QPalette::Midlight, QColor("#34373c"));
        palette.setColor(group, QPalette::Mid, QColor("#303238"));
        palette.setColor(group, QPalette::Dark, QColor("#111214"));
        palette.setColor(group, QPalette::Shadow, QColor("#090a0b"));
        palette.setColor(group, QPalette::PlaceholderText, QColor("#85898f"));
    }

    palette.setColor(QPalette::Disabled, QPalette::Window, QColor("#202124"));
    palette.setColor(QPalette::Disabled, QPalette::WindowText, QColor("#85898f"));
    palette.setColor(QPalette::Disabled, QPalette::Base, QColor("#17181a"));
    palette.setColor(QPalette::Disabled, QPalette::AlternateBase, QColor("#25272b"));
    palette.setColor(QPalette::Disabled, QPalette::ToolTipBase, QColor("#25272b"));
    palette.setColor(QPalette::Disabled, QPalette::ToolTipText, QColor("#85898f"));
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor("#85898f"));
    palette.setColor(QPalette::Disabled, QPalette::Button, QColor("#2b2d31"));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor("#85898f"));
    palette.setColor(QPalette::Disabled, QPalette::BrightText, QColor("#ffffff"));
    palette.setColor(QPalette::Disabled, QPalette::Link, QColor("#6d91bd"));
    palette.setColor(QPalette::Disabled, QPalette::Highlight, QColor("#303c49"));
    palette.setColor(QPalette::Disabled, QPalette::HighlightedText, QColor("#aeb4bc"));
    palette.setColor(QPalette::Disabled, QPalette::Light, QColor("#41444a"));
    palette.setColor(QPalette::Disabled, QPalette::Midlight, QColor("#34373c"));
    palette.setColor(QPalette::Disabled, QPalette::Mid, QColor("#303238"));
    palette.setColor(QPalette::Disabled, QPalette::Dark, QColor("#111214"));
    palette.setColor(QPalette::Disabled, QPalette::Shadow, QColor("#090a0b"));
    palette.setColor(QPalette::Disabled, QPalette::PlaceholderText, QColor("#686d75"));
    app.setPalette(palette);
}

inline void applyOpenConnectTheme(QApplication& app, const QString& mode, QWidget* mainWindow = nullptr)
{
    // Capture the original Windows light palette once, before any custom theme is applied.
    static const QPalette originalLightPalette = app.palette();
    bool systemDark = app.styleHints()->colorScheme() == Qt::ColorScheme::Dark;
#ifdef Q_OS_WIN
    QSettings windowsTheme(
        QStringLiteral("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize"),
        QSettings::NativeFormat);
    if (windowsTheme.contains(QStringLiteral("AppsUseLightTheme")))
        systemDark = windowsTheme.value(QStringLiteral("AppsUseLightTheme"), 1).toInt() == 0;
#endif

    const bool dark = mode == QStringLiteral("dark")
        || (mode == QStringLiteral("system") && systemDark);
    const QString targetStyle = dark ? QStringLiteral("windows11") : QStringLiteral("windowsvista");

    // Light deliberately uses the same Windows Vista style key used by
    // the official OpenConnect GUI. Dark uses Qt's Windows 11 style with a dark palette.
    if (!app.style() || app.style()->objectName().compare(targetStyle, Qt::CaseInsensitive) != 0) {
        QStyle* nativeStyle = QStyleFactory::create(targetStyle);
        if (!nativeStyle) {
            const QString fallback = dark ? QStringLiteral("windows11") : QStringLiteral("windows");
            nativeStyle = QStyleFactory::create(fallback);
        }
        if (nativeStyle)
            app.setStyle(nativeStyle);
    }

    if (dark)
        setOpenConnectDarkPalette(app);
    else
        app.setPalette(originalLightPalette);

#ifdef Q_OS_WIN
    const BOOL useDarkTitleBar = dark ? TRUE : FALSE;
    OpenConnectDwmThemeContext context{ useDarkTitleBar, GetCurrentProcessId() };
    EnumWindows(applyOpenConnectDwmThemeToProcessWindows, reinterpret_cast<LPARAM>(&context));
    if (mainWindow)
        setOpenConnectDwmTheme(reinterpret_cast<HWND>(mainWindow->winId()), useDarkTitleBar);
    DwmFlush();
#endif
}
