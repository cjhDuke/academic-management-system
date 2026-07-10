#include "AppSettings.h"

#include <QSettings>

namespace
{
constexpr auto groupName = "database";
}

DbConfig AppSettings::databaseConfig()
{
    const DbConfig defaults;
    QSettings settings;
    settings.beginGroup(QString::fromLatin1(groupName));

    DbConfig config;
    config.host = settings.value(QStringLiteral("host"), defaults.host).toString();
    config.port = settings.value(QStringLiteral("port"), defaults.port).toInt();
    config.databaseName = settings.value(QStringLiteral("databaseName"), defaults.databaseName).toString();
    config.username = settings.value(QStringLiteral("username"), defaults.username).toString();
    config.password = settings.value(QStringLiteral("password"), defaults.password).toString();
    config.schema = settings.value(QStringLiteral("schema"), defaults.schema).toString();

    settings.endGroup();
    return config;
}

void AppSettings::saveDatabaseConfig(const DbConfig &config)
{
    QSettings settings;
    settings.beginGroup(QString::fromLatin1(groupName));
    settings.setValue(QStringLiteral("host"), config.host);
    settings.setValue(QStringLiteral("port"), config.port);
    settings.setValue(QStringLiteral("databaseName"), config.databaseName);
    settings.setValue(QStringLiteral("username"), config.username);
    settings.setValue(QStringLiteral("password"), config.password);
    settings.setValue(QStringLiteral("schema"), config.schema);
    settings.endGroup();
}
