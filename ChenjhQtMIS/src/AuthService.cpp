#include "AuthService.h"

#include "DatabaseManager.h"
#include "Security.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

bool AuthService::execute(const QString &sql, QString *errorMessage)
{
    QSqlQuery query(DatabaseManager::instance().database());
    if (!query.exec(sql)) {
        if (errorMessage) {
            *errorMessage = query.lastError().text();
        }
        return false;
    }
    return true;
}

bool AuthService::ensureAccountTable(QString *errorMessage)
{
    const QString table = DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_UserAccounts11"));
    const QString students = DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Students11"));
    const QString teachers = DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Teachers11"));

    const QString createSql = QString::fromUtf8(R"SQL(
CREATE TABLE IF NOT EXISTS %1 (
    "cjh_Username11" VARCHAR(60) NOT NULL,
    "cjh_PasswordHash11" VARCHAR(64) NOT NULL,
    "cjh_Role11" VARCHAR(20) NOT NULL,
    "cjh_Sno11" VARCHAR(20),
    "cjh_Tno11" VARCHAR(20),
    "cjh_IsEnabled11" BOOLEAN NOT NULL DEFAULT TRUE,
    "cjh_CreatedAt11" TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT "pk_Chenjh_UserAccounts11" PRIMARY KEY ("cjh_Username11"),
    CONSTRAINT "ck_Chenjh_UserAccounts_Role11" CHECK ("cjh_Role11" IN ('ADMIN', 'TEACHER', 'STUDENT')),
    CONSTRAINT "fk_Chenjh_UserAccounts_Students11" FOREIGN KEY ("cjh_Sno11") REFERENCES %2 ("cjh_Sno11"),
    CONSTRAINT "fk_Chenjh_UserAccounts_Teachers11" FOREIGN KEY ("cjh_Tno11") REFERENCES %3 ("cjh_Tno11")
)
)SQL").arg(table, students, teachers);

    if (!execute(createSql, errorMessage)) {
        return false;
    }

    if (!accountExists(Security::defaultAdminUsername(), errorMessage)) {
        if (!insertAccount(Security::defaultAdminUsername(), QStringLiteral("admin123"), Role::Admin, QString(), QString(), errorMessage)) {
            return false;
        }
    }

    QSqlQuery studentQuery(DatabaseManager::instance().database());
    if (!studentQuery.exec(QStringLiteral("SELECT \"cjh_Sno11\" FROM %1 ORDER BY \"cjh_Sno11\"").arg(students))) {
        if (errorMessage) {
            *errorMessage = studentQuery.lastError().text();
        }
        return false;
    }
    while (studentQuery.next()) {
        const QString sno = studentQuery.value(0).toString();
        const QString username = Security::defaultStudentUsername(sno);
        if (!accountExists(username, errorMessage)) {
            if (!insertAccount(username, QStringLiteral("123456"), Role::Student, sno, QString(), errorMessage)) {
                return false;
            }
        }
    }

    QSqlQuery teacherQuery(DatabaseManager::instance().database());
    if (!teacherQuery.exec(QStringLiteral("SELECT \"cjh_Tno11\" FROM %1 ORDER BY \"cjh_Tno11\"").arg(teachers))) {
        if (errorMessage) {
            *errorMessage = teacherQuery.lastError().text();
        }
        return false;
    }
    while (teacherQuery.next()) {
        const QString tno = teacherQuery.value(0).toString();
        const QString username = Security::defaultTeacherUsername(tno);
        if (!accountExists(username, errorMessage)) {
            if (!insertAccount(username, QStringLiteral("123456"), Role::Teacher, QString(), tno, errorMessage)) {
                return false;
            }
        }
    }

    return true;
}

bool AuthService::accountExists(const QString &username, QString *errorMessage)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("SELECT COUNT(*) FROM %1 WHERE \"cjh_Username11\" = ?")
                      .arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_UserAccounts11"))));
    query.addBindValue(username);
    if (!query.exec() || !query.next()) {
        if (errorMessage) {
            *errorMessage = query.lastError().text();
        }
        return false;
    }
    return query.value(0).toInt() > 0;
}

bool AuthService::insertAccount(const QString &username,
                                const QString &plainPassword,
                                Role::Type role,
                                const QString &studentNo,
                                const QString &teacherNo,
                                QString *errorMessage)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("INSERT INTO %1 "
                                 "(\"cjh_Username11\", \"cjh_PasswordHash11\", \"cjh_Role11\", \"cjh_Sno11\", \"cjh_Tno11\") "
                                 "VALUES (?, ?, ?, ?, ?)")
                      .arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_UserAccounts11"))));
    query.addBindValue(username);
    query.addBindValue(Security::passwordHash(plainPassword));
    query.addBindValue(Role::toDatabaseValue(role));
    query.addBindValue(studentNo.isEmpty() ? QVariant() : QVariant(studentNo));
    query.addBindValue(teacherNo.isEmpty() ? QVariant() : QVariant(teacherNo));
    if (!query.exec()) {
        if (errorMessage) {
            *errorMessage = query.lastError().text();
        }
        return false;
    }
    return true;
}

bool AuthService::login(const QString &username, const QString &password, CurrentUser *user, QString *errorMessage)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("SELECT \"cjh_Username11\", \"cjh_PasswordHash11\", \"cjh_Role11\", "
                                 "\"cjh_Sno11\", \"cjh_Tno11\" FROM %1 "
                                 "WHERE \"cjh_Username11\" = ? AND \"cjh_IsEnabled11\" = TRUE")
                      .arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_UserAccounts11"))));
    query.addBindValue(username.trimmed());
    if (!query.exec()) {
        if (errorMessage) {
            *errorMessage = query.lastError().text();
        }
        return false;
    }
    if (!query.next()) {
        if (errorMessage) {
            *errorMessage = QString::fromUtf8("账号不存在或已被停用。");
        }
        return false;
    }

    if (query.value(1).toString() != Security::passwordHash(password)) {
        if (errorMessage) {
            *errorMessage = QString::fromUtf8("密码错误。");
        }
        return false;
    }

    CurrentUser result;
    result.username = query.value(0).toString();
    result.role = Role::fromDatabaseValue(query.value(2).toString());
    result.studentNo = query.value(3).toString();
    result.teacherNo = query.value(4).toString();

    if (result.role == Role::Unknown) {
        if (errorMessage) {
            *errorMessage = QString::fromUtf8("账号角色无效，请联系管理员。");
        }
        return false;
    }
    if (result.role == Role::Student && result.studentNo.isEmpty()) {
        if (errorMessage) {
            *errorMessage = QString::fromUtf8("学生账号未关联学号，请联系管理员。");
        }
        return false;
    }
    if (result.role == Role::Teacher && result.teacherNo.isEmpty()) {
        if (errorMessage) {
            *errorMessage = QString::fromUtf8("教师账号未关联教师编号，请联系管理员。");
        }
        return false;
    }

    if (result.role == Role::Student && !result.studentNo.isEmpty()) {
        QSqlQuery nameQuery(DatabaseManager::instance().database());
        nameQuery.prepare(QStringLiteral("SELECT \"cjh_Sname11\" FROM %1 WHERE \"cjh_Sno11\" = ?")
                              .arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Students11"))));
        nameQuery.addBindValue(result.studentNo);
        if (nameQuery.exec() && nameQuery.next()) {
            result.displayName = nameQuery.value(0).toString();
        }
    } else if (result.role == Role::Teacher && !result.teacherNo.isEmpty()) {
        QSqlQuery nameQuery(DatabaseManager::instance().database());
        nameQuery.prepare(QStringLiteral("SELECT \"cjh_Tname11\" FROM %1 WHERE \"cjh_Tno11\" = ?")
                              .arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Teachers11"))));
        nameQuery.addBindValue(result.teacherNo);
        if (nameQuery.exec() && nameQuery.next()) {
            result.displayName = nameQuery.value(0).toString();
        }
    } else if (result.role == Role::Admin) {
        result.displayName = QString::fromUtf8("系统管理员");
    }

    if (result.displayName.isEmpty()) {
        result.displayName = result.username;
    }

    if (user) {
        *user = result;
    }
    return true;
}
