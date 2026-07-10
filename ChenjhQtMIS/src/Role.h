#ifndef ROLE_H
#define ROLE_H

#include <QString>

namespace Role
{
enum Type {
    Admin,
    Teacher,
    Student,
    Unknown
};

Type fromDatabaseValue(const QString &value);
QString toDatabaseValue(Type role);
QString label(Type role);
}

#endif
