#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include "AuthService.h"

#include <QDialog>

class QLabel;
class QLineEdit;

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(AuthService *authService, QWidget *parent = nullptr);
    CurrentUser currentUser() const;

private slots:
    void login();
    void initializeAccounts();
    void openDatabaseSettings();
    void togglePasswordVisibility();

private:
    bool ensureAccounts();

    AuthService *m_authService;
    CurrentUser m_user;
    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QLabel *m_statusLabel;
    bool m_accountsReady = false;
};

#endif
