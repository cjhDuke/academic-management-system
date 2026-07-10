#ifndef AUTHSERVICE_H
#define AUTHSERVICE_H

#include "Role.h"

#include <QString>

struct CurrentUser
{
    QString username;
    Role::Type role = Role::Unknown;
    QString displayName;
    QString studentNo;
    QString teacherNo;
};

class AuthService
{
public:
    bool ensureAccountTable(QString *errorMessage);
    bool login(const QString &username, const QString &password, CurrentUser *user, QString *errorMessage);

private:
    bool execute(const QString &sql, QString *errorMessage);
    bool accountExists(const QString &username, QString *errorMessage);
    bool insertAccount(const QString &username,
                       const QString &plainPassword,
                       Role::Type role,
                       const QString &studentNo,
                       const QString &teacherNo,
                       QString *errorMessage);
};

#endif
