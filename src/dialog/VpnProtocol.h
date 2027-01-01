#pragma once

#include <QMetaType>
#include <QString>

struct VpnProtocol {
    unsigned index = 0;
    QString name;
    QString prettyName;
    QString description;
};

//Q_DECLARE_METATYPE(VpnProtocol)
