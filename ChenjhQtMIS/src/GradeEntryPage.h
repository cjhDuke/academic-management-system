#ifndef GRADEENTRYPAGE_H
#define GRADEENTRYPAGE_H

#include <QModelIndex>
#include <QWidget>

class EditableGradeModel;
class QComboBox;
class QLabel;
class QPushButton;
class QSqlQueryModel;
class QTableView;

class GradeEntryPage : public QWidget
{
    Q_OBJECT

public:
    explicit GradeEntryPage(const QString &teacherNo, QWidget *parent = nullptr);

private slots:
    void loadOfferings();
    void refreshGrades();
    void saveEditedGrade(const QModelIndex &index);
    void generateStatistics();
    void submitGrades();

private:
    QString currentOfferingNo() const;
    QString currentTeacherNo() const;
    QString currentGradeStatus() const;

    QString m_teacherNo;
    QComboBox *m_offeringCombo;
    QTableView *m_gradeView;
    QTableView *m_statisticsView;
    EditableGradeModel *m_gradeModel;
    QSqlQueryModel *m_statisticsModel;
    QLabel *m_statusLabel;
    QLabel *m_gradeStatusLabel;
    QLabel *m_instructionLabel;
    QPushButton *m_submitButton;
    bool m_saving = false;
};

#endif
