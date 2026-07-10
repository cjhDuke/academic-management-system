#include "SqlUtils.h"

QString SqlUtils::quotedLiteral(const QString &value)
{
    return QStringLiteral("'%1'").arg(QString(value).replace(QStringLiteral("'"), QStringLiteral("''")));
}

QString SqlUtils::procedureCall(const QString &qualifiedProcedure, const QStringList &sqlArguments)
{
    return QStringLiteral("CALL %1(%2)").arg(qualifiedProcedure, sqlArguments.join(QStringLiteral(", ")));
}
