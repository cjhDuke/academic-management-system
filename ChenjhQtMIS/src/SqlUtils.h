#ifndef SQLUTILS_H
#define SQLUTILS_H

#include <QString>
#include <QStringList>

class SqlUtils
{
public:
    static QString quotedLiteral(const QString &value);
    static QString procedureCall(const QString &qualifiedProcedure, const QStringList &sqlArguments);
};

#endif
