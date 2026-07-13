#ifndef TABLEPAGE_H
#define TABLEPAGE_H

#include <QWidget>

class QLabel;
class QComboBox;
class QLineEdit;
class QPushButton;
class QSqlTableModel;
class QTableView;

class TablePage : public QWidget
{
    Q_OBJECT

public:
    explicit TablePage(const QString &title, const QString &tableName, QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void addRow();
    void removeSelectedRows();
    void submitChanges();
    void revertChanges();
    void applyFilter();
    void resetFilter();

private:
    bool selectWithCandidateNames(QString *errorMessage);
    void applyChineseHeaders();
    void configureDelegates();
    void populateFilterFields();
    QString buildFilterExpression() const;
    QString fieldLabel(const QString &fieldName) const;

    QString m_title;
    QString m_tableName;
    QSqlTableModel *m_model;
    QTableView *m_view;
    QComboBox *m_filterFieldCombo;
    QLineEdit *m_filterEdit;
    QLabel *m_statusLabel;
};

#endif
