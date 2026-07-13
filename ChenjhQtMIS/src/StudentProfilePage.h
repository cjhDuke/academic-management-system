#ifndef STUDENTPROFILEPAGE_H
#define STUDENTPROFILEPAGE_H

#include <QWidget>

class QLabel;
class QLineEdit;

class StudentProfilePage : public QWidget
{
    Q_OBJECT

public:
    explicit StudentProfilePage(const QString &studentNo, QWidget *parent = nullptr);

private slots:
    void refresh();
    void saveContact();

private:
    QString m_studentNo;
    QLabel *m_studentNoValue;
    QLabel *m_nameValue;
    QLabel *m_classValue;
    QLabel *m_creditsValue;
    QLineEdit *m_phoneEdit;
    QLineEdit *m_addressEdit;
    QLabel *m_statusLabel;
};

#endif

