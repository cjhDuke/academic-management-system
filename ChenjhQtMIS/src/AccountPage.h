#ifndef ACCOUNTPAGE_H
#define ACCOUNTPAGE_H

#include <QWidget>

class QLabel;
class QComboBox;
class QLineEdit;
class AccountFilterProxyModel;
class QSqlQueryModel;
class QTableView;

class AccountPage : public QWidget
{
    Q_OBJECT

public:
    explicit AccountPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void createAccount();
    void resetPassword();
    void enableSelectedAccount();
    void disableSelectedAccount();
    void applyFilters();
    void resetFilters();

private:
    QString selectedUsername() const;
    bool updateEnabled(const QString &username, bool enabled);

    QSqlQueryModel *m_model;
    AccountFilterProxyModel *m_proxy;
    QTableView *m_view;
    QLineEdit *m_filterEdit;
    QComboBox *m_roleCombo;
    QComboBox *m_statusCombo;
    QLabel *m_statusLabel;
};

#endif
