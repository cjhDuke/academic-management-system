#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>
#include <QStringList>

struct DbConfig
{
    QString host = QStringLiteral("192.168.174.128");
    int port = 26000;
    QString databaseName = QStringLiteral("ChenjhMIS11");
    QString username = QStringLiteral("cjh_mis11");
    QString password = QStringLiteral("CourseDesign@2026#11");
    QString schema = QStringLiteral("cjh_mis11");
};

class DatabaseManager
{
public:
    static DatabaseManager &instance();

    bool open(const DbConfig &config, QString *errorMessage);
    void close();
    bool isOpen() const;
    QSqlDatabase database() const;
    DbConfig config() const;
    QString schema() const;
    QString quotedSchema() const;
    QString qualifiedName(const QString &name) const;
    QString connectionSummary() const;
    QStringList availableDrivers() const;
    bool runSimpleQuery(const QString &sql, QString *errorMessage) const;

private:
    DatabaseManager() = default;

    DbConfig m_config;
    QString m_connectionName = QStringLiteral("ChenjhQtMISConnection");
};

#endif
