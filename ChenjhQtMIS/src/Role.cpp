#include "Role.h"

namespace Role
{
Type fromDatabaseValue(const QString &value)
{
    const QString normalized = value.trimmed().toUpper();
    if (normalized == QLatin1String("ADMIN")) {
        return Admin;
    }
    if (normalized == QLatin1String("TEACHER")) {
        return Teacher;
    }
    if (normalized == QLatin1String("STUDENT")) {
        return Student;
    }
    return Unknown;
}

QString toDatabaseValue(Type role)
{
    switch (role) {
    case Admin:
        return QStringLiteral("ADMIN");
    case Teacher:
        return QStringLiteral("TEACHER");
    case Student:
        return QStringLiteral("STUDENT");
    default:
        return QStringLiteral("UNKNOWN");
    }
}

QString label(Type role)
{
    switch (role) {
    case Admin:
        return QString::fromUtf8("管理员");
    case Teacher:
        return QString::fromUtf8("教师");
    case Student:
        return QString::fromUtf8("学生");
    default:
        return QString::fromUtf8("未知");
    }
}
}
