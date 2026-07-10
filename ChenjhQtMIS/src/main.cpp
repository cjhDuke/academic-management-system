#include "AuthService.h"
#include "AppSettings.h"
#include "AppStyle.h"
#include "ConnectionDialog.h"
#include "DatabaseManager.h"
#include "LoginDialog.h"
#include "MainWindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QString::fromUtf8("高校教务管理系统"));
    QApplication::setOrganizationName(QStringLiteral("ChenjhMIS11"));
    AppStyle::apply(&app);

    const DbConfig startupConfig = AppSettings::databaseConfig();
    QString connectionError;
    bool connected = DatabaseManager::instance().open(startupConfig, &connectionError);
    if (connected) {
        connected = DatabaseManager::instance().runSimpleQuery(
            QStringLiteral("SELECT current_database(), current_user, current_schema()"), &connectionError);
    }
    if (!connected) {
        ConnectionDialog connectionDialog;
        if (connectionDialog.exec() != QDialog::Accepted) {
            return 0;
        }
    }

    AuthService authService;

    bool showLoginAgain = true;
    while (showLoginAgain) {
        showLoginAgain = false;

        LoginDialog loginDialog(&authService);
        if (loginDialog.exec() != QDialog::Accepted) {
            break;
        }

        MainWindow window(loginDialog.currentUser());
        QObject::connect(&window, &MainWindow::logoutRequested, [&showLoginAgain]() {
            showLoginAgain = true;
        });
        window.show();
        app.exec();
    }

    return 0;
}
