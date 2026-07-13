#ifndef COURSESELECTIONPAGE_H
#define COURSESELECTIONPAGE_H

#include <QWidget>

class QComboBox;
class QLabel;
class QSqlQueryModel;
class QTableView;

class CourseSelectionPage : public QWidget
{
    Q_OBJECT

public:
    explicit CourseSelectionPage(const QString &studentNo, QWidget *parent = nullptr);

private slots:
    void loadTerms();
    void refresh();
    void enrollSelected();
    void dropSelected();

private:
    QString selectedOffering(QTableView *view, QSqlQueryModel *model) const;

    QString m_studentNo;
    QComboBox *m_termCombo;
    QTableView *m_availableView;
    QTableView *m_selectedView;
    QSqlQueryModel *m_availableModel;
    QSqlQueryModel *m_selectedModel;
    QLabel *m_statusLabel;
};

#endif

