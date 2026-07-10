#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "AuthService.h"

#include <QMainWindow>
#include <QVector>

class QComboBox;
class QLabel;
class QLineEdit;
class QStackedWidget;
class QToolButton;
class QVBoxLayout;
class QWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const CurrentUser &user, QWidget *parent = nullptr);

signals:
    void logoutRequested();

private slots:
    void logoutToLogin();
    void exitApplication();
    void recalcAllCredits();
    void resetAccountPassword();
    void setAccountEnabled();
    void openCommandResult();

private:
    struct PageEntry {
        QString module;
        QString title;
        QString icon;
        QWidget *page = nullptr;
    };

    void addPage(const QString &module, const QString &title, const QString &icon, QWidget *page);
    void buildNavigation();
    void selectModule(const QString &module);
    void navigateToPage(int index);
    void navigateToTitle(const QString &title);
    int pageIndexForTitle(const QString &title) const;
    QWidget *createDashboard();
    QWidget *createAdminMaintenancePage();
    void addStudentPages();
    void addTeacherPages();
    void addAdminPages();
    QString qn(const QString &name) const;
    QString sqlLiteral(const QString &value) const;

    CurrentUser m_user;
    QVector<PageEntry> m_entries;
    QStackedWidget *m_pages;
    QVBoxLayout *m_railNavigation;
    QComboBox *m_pageSelector;
    QLineEdit *m_commandSearch;
    QLabel *m_contextLabel;
    QVector<QToolButton *> m_railButtons;
    bool m_groupedNavigation = false;
};

#endif
