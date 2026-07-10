#ifndef CONNECTIONDIALOG_H
#define CONNECTIONDIALOG_H

#include "DatabaseManager.h"

#include <QDialog>

class QLabel;
class QCheckBox;
class QLineEdit;
class QSpinBox;

class ConnectionDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ConnectionDialog(QWidget *parent = nullptr);
    DbConfig config() const;

private slots:
    void tryConnect();

private:
    QLineEdit *m_hostEdit;
    QSpinBox *m_portSpin;
    QLineEdit *m_databaseEdit;
    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QLineEdit *m_schemaEdit;
    QCheckBox *m_rememberCheck;
    QLabel *m_driverLabel;
};

#endif
