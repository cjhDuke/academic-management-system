#include "Security.h"

#include <QCryptographicHash>

QString Security::passwordHash(const QString &password)
{
    return QString::fromLatin1(QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex());
}

QString Security::defaultAdminUsername()
{
    return QStringLiteral("admin");
}

QString Security::defaultStudentUsername(const QString &studentNo)
{
    return studentNo.trimmed();
}

QString Security::defaultTeacherUsername(const QString &teacherNo)
{
    return teacherNo.trimmed();
}
