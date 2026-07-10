#include <QtTest>

#include <QSqlDatabase>

#include "DatabaseManager.h"
#include "FilterUtils.h"
#include "Role.h"
#include "Security.h"
#include "SqlUtils.h"

class CoreTests : public QObject
{
    Q_OBJECT

private slots:
    void hashesPasswordsWithSha256();
    void convertsRolesToChineseLabels();
    void buildsDefaultAccountNames();
    void usesCourseDesignDatabaseDefaults();
    void mapsViewFilterFieldsToProxyColumns();
    void buildsOpenGaussProcedureCallsWithoutPlaceholders();
    void qtCanSeePostgresqlDriver();
};

void CoreTests::hashesPasswordsWithSha256()
{
    QCOMPARE(Security::passwordHash("admin123"),
             QString("240be518fabd2724ddb6f04eeb1da5967448d7e831c08c8fa822809f74c720a9"));
    QCOMPARE(Security::passwordHash("123456"),
             QString("8d969eef6ecad3c29a3a629280e686cf0c3f5d5a86aff3ca12020c923adc6c92"));
}

void CoreTests::convertsRolesToChineseLabels()
{
    QCOMPARE(Role::label(Role::Admin), QString::fromUtf8("管理员"));
    QCOMPARE(Role::label(Role::Teacher), QString::fromUtf8("教师"));
    QCOMPARE(Role::label(Role::Student), QString::fromUtf8("学生"));
    QCOMPARE(Role::fromDatabaseValue("ADMIN"), Role::Admin);
    QCOMPARE(Role::fromDatabaseValue("TEACHER"), Role::Teacher);
    QCOMPARE(Role::fromDatabaseValue("STUDENT"), Role::Student);
}

void CoreTests::buildsDefaultAccountNames()
{
    QCOMPARE(Security::defaultStudentUsername("S20241101"), QString("S20241101"));
    QCOMPARE(Security::defaultTeacherUsername("T001"), QString("T001"));
    QCOMPARE(Security::defaultAdminUsername(), QString("admin"));
}

void CoreTests::usesCourseDesignDatabaseDefaults()
{
    const DbConfig config;
    QCOMPARE(config.host, QStringLiteral("192.168.174.128"));
    QCOMPARE(config.port, 26000);
    QCOMPARE(config.databaseName, QStringLiteral("ChenjhMIS11"));
    QCOMPARE(config.username, QStringLiteral("cjh_mis11"));
    QCOMPARE(config.password, QStringLiteral("CourseDesign@2026#11"));
    QCOMPARE(config.schema, QStringLiteral("cjh_mis11"));
}

void CoreTests::mapsViewFilterFieldsToProxyColumns()
{
    const QStringList headers = {QString::fromUtf8("学号"), QString::fromUtf8("姓名"), QString::fromUtf8("课程名称"), QString::fromUtf8("成绩")};
    QCOMPARE(FilterUtils::proxyColumnForField(headers, QString()), -1);
    QCOMPARE(FilterUtils::proxyColumnForField(headers, QString::fromUtf8("全部字段")), -1);
    QCOMPARE(FilterUtils::proxyColumnForField(headers, QString::fromUtf8("课程名称")), 2);
    QCOMPARE(FilterUtils::proxyColumnForField(headers, QString::fromUtf8("不存在")), -1);
}

void CoreTests::buildsOpenGaussProcedureCallsWithoutPlaceholders()
{
    const QString sql = SqlUtils::procedureCall(
        QStringLiteral("\"cjh_mis11\".\"proc_Chenjh_Innov_RecordGrade11\""),
        {SqlUtils::quotedLiteral(QStringLiteral("S2024'1201")),
         SqlUtils::quotedLiteral(QStringLiteral("OFF007")),
         QStringLiteral("70.00"),
         SqlUtils::quotedLiteral(QStringLiteral("T001"))});
    QCOMPARE(sql,
             QStringLiteral("CALL \"cjh_mis11\".\"proc_Chenjh_Innov_RecordGrade11\"('S2024''1201', 'OFF007', 70.00, 'T001')"));
    QVERIFY(!sql.contains(QLatin1Char('?')));
}

void CoreTests::qtCanSeePostgresqlDriver()
{
    QVERIFY2(QSqlDatabase::drivers().contains(QStringLiteral("QPSQL")),
             qPrintable(QStringLiteral("Available Qt SQL drivers: %1").arg(QSqlDatabase::drivers().join(QStringLiteral(", ")))));
}

QTEST_MAIN(CoreTests)
#include "tst_core.moc"
