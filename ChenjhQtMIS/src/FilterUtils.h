#ifndef FILTERUTILS_H
#define FILTERUTILS_H

#include <QString>
#include <QStringList>

class FilterUtils
{
public:
    static int proxyColumnForField(const QStringList &headers, const QString &fieldLabel);
};

#endif
