#ifndef GRADESUBMISSIONPAGE_H
#define GRADESUBMISSIONPAGE_H

#include <QWidget>

class QLabel;
class QSqlQueryModel;
class QTableView;

class GradeSubmissionPage : public QWidget
{
    Q_OBJECT

public:
    explicit GradeSubmissionPage(const QString &adminUsername, QWidget *parent = nullptr);

private slots:
    void refresh();
    void reopenSelected();

private:
    QString m_adminUsername;
    QTableView *m_view;
    QSqlQueryModel *m_model;
    QLabel *m_statusLabel;
};

#endif

