#ifndef SECURITY_H
#define SECURITY_H

#include <QString>

class Security
{
public:
    static QString passwordHash(const QString &password);
    static QString defaultAdminUsername();
    static QString defaultStudentUsername(const QString &studentNo);
    static QString defaultTeacherUsername(const QString &teacherNo);
};

#endif
