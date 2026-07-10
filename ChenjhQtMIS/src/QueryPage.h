#ifndef QUERYPAGE_H
#define QUERYPAGE_H

#include <QWidget>

class QLabel;
class QComboBox;
class QLineEdit;
class QPushButton;
class QSortFilterProxyModel;
class QSqlQueryModel;
class QTableView;

class QueryPage : public QWidget
{
    Q_OBJECT

public:
    explicit QueryPage(const QString &title, const QString &sql, QWidget *parent = nullptr);
    void setSql(const QString &sql);

public slots:
    void refresh();

private slots:
    void applyFilter();
    void resetFilter();

private:
    void populateFilterFields();
    QStringList currentHeaders() const;
    void updateStatus();

    QString m_title;
    QString m_sql;
    QSqlQueryModel *m_model;
    QSortFilterProxyModel *m_proxy;
    QTableView *m_view;
    QComboBox *m_filterFieldCombo;
    QLineEdit *m_filterEdit;
    QLabel *m_statusLabel;
    QPushButton *m_refreshButton;
};

#endif
