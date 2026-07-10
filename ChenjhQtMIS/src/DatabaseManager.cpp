#include "DatabaseManager.h"

#include <QSqlError>
#include <QSqlQuery>

DatabaseManager &DatabaseManager::instance()
{
    static DatabaseManager manager;
    return manager;
}

bool DatabaseManager::open(const DbConfig &config, QString *errorMessage)
{
    close();
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QPSQL"))) {
        if (errorMessage) {
            *errorMessage = QString::fromUtf8("Qt 未加载 QPSQL 驱动。请确认 qsqlpsql.dll 及 libpq.dll 等依赖可用。当前可用驱动：%1")
                                .arg(QSqlDatabase::drivers().join(QStringLiteral(", ")));
        }
        return false;
    }

    QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QPSQL"), m_connectionName);
    db.setHostName(config.host);
    db.setPort(config.port);
    db.setDatabaseName(config.databaseName);
    db.setUserName(config.username);
    db.setPassword(config.password);
    db.setConnectOptions(QStringLiteral("connect_timeout=8"));

    if (!db.open()) {
        if (errorMessage) {
            *errorMessage = db.lastError().text();
        }
        close();
        return false;
    }

    m_config = config;
    QSqlQuery query(db);
    if (!query.exec(QStringLiteral("SET search_path TO \"%1\"").arg(config.schema))) {
        if (errorMessage) {
            *errorMessage = query.lastError().text();
        }
        close();
        return false;
    }

    return true;
}

void DatabaseManager::close()
{
    if (QSqlDatabase::contains(m_connectionName)) {
        QSqlDatabase db = QSqlDatabase::database(m_connectionName, false);
        if (db.isOpen()) {
            db.close();
        }
        db = QSqlDatabase();
        QSqlDatabase::removeDatabase(m_connectionName);
    }
}

bool DatabaseManager::isOpen() const
{
    if (!QSqlDatabase::contains(m_connectionName)) {
        return false;
    }
    return QSqlDatabase::database(m_connectionName).isOpen();
}

QSqlDatabase DatabaseManager::database() const
{
    return QSqlDatabase::database(m_connectionName);
}

DbConfig DatabaseManager::config() const
{
    return m_config;
}

QString DatabaseManager::schema() const
{
    return m_config.schema;
}

QString DatabaseManager::quotedSchema() const
{
    return QStringLiteral("\"%1\"").arg(m_config.schema);
}

QString DatabaseManager::qualifiedName(const QString &name) const
{
    return QStringLiteral("\"%1\".\"%2\"").arg(m_config.schema, name);
}

QString DatabaseManager::connectionSummary() const
{
    return QString::fromUtf8("%1:%2 / %3 / schema=%4 / user=%5")
        .arg(m_config.host)
        .arg(m_config.port)
        .arg(m_config.databaseName, m_config.schema, m_config.username);
}

QStringList DatabaseManager::availableDrivers() const
{
    return QSqlDatabase::drivers();
}

bool DatabaseManager::runSimpleQuery(const QString &sql, QString *errorMessage) const
{
    QSqlQuery query(database());
    if (!query.exec(sql)) {
        if (errorMessage) {
            *errorMessage = query.lastError().text();
        }
        return false;
    }
    return true;
}
