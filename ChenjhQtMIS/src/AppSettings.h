#ifndef APPSETTINGS_H
#define APPSETTINGS_H

#include "DatabaseManager.h"

class AppSettings
{
public:
    static DbConfig databaseConfig();
    static void saveDatabaseConfig(const DbConfig &config);
};

#endif
