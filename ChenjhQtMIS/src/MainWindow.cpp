#include "MainWindow.h"

#include "AccountPage.h"
#include "AppIcons.h"
#include "CourseSelectionPage.h"
#include "DatabaseManager.h"
#include "GradeEntryPage.h"
#include "GradeSubmissionPage.h"
#include "QueryPage.h"
#include "Security.h"
#include "StudentProfilePage.h"
#include "TablePage.h"

#include <algorithm>
#include <QAction>
#include <QApplication>
#include <QComboBox>
#include <QCompleter>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QStackedWidget>
#include <QStringListModel>
#include <QToolButton>
#include <QVBoxLayout>
#include <utility>

namespace
{
QFrame *makeMetricCard(const QString &label, const QString &value, const QString &color, QWidget *parent)
{
    auto *card = new QFrame(parent);
    card->setObjectName(QStringLiteral("MetricCard"));
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(16, 13, 16, 13);
    layout->setSpacing(4);

    auto *labelWidget = new QLabel(label, card);
    labelWidget->setObjectName(QStringLiteral("MetricLabel"));
    auto *valueWidget = new QLabel(value, card);
    valueWidget->setObjectName(QStringLiteral("MetricValue"));
    valueWidget->setStyleSheet(QStringLiteral("color: %1; background: transparent;").arg(color));
    valueWidget->setWordWrap(true);
    layout->addWidget(labelWidget);
    layout->addWidget(valueWidget);
    return card;
}

QString accessSummary(Role::Type role)
{
    if (role == Role::Admin) {
        return QString::fromUtf8("全部管理模块");
    }
    if (role == Role::Teacher) {
        return QString::fromUtf8("任课与成绩维护");
    }
    return QString::fromUtf8("个人学业数据");
}
}

MainWindow::MainWindow(const CurrentUser &user, QWidget *parent)
    : QMainWindow(parent)
    , m_user(user)
    , m_pages(new QStackedWidget(this))
    , m_railNavigation(nullptr)
    , m_pageSelector(new QComboBox(this))
    , m_commandSearch(new QLineEdit(this))
    , m_contextLabel(new QLabel(this))
    , m_groupedNavigation(user.role == Role::Admin)
{
    setWindowTitle(QString::fromUtf8("高校教务管理系统 - %1").arg(Role::label(user.role)));
    resize(1440, 860);
    setMinimumSize(1180, 700);

    auto *central = new QWidget(this);
    auto *root = new QHBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto *rail = new QFrame(central);
    rail->setObjectName(QStringLiteral("Rail"));
    rail->setFixedWidth(68);
    auto *railLayout = new QVBoxLayout(rail);
    railLayout->setContentsMargins(12, 14, 12, 12);
    railLayout->setSpacing(4);

    auto *brand = new QLabel(QString::fromUtf8("教"), rail);
    brand->setObjectName(QStringLiteral("RailBrand"));
    brand->setAlignment(Qt::AlignCenter);
    brand->setFixedSize(40, 40);
    railLayout->addWidget(brand, 0, Qt::AlignHCenter);
    railLayout->addSpacing(18);

    m_railNavigation = new QVBoxLayout;
    m_railNavigation->setSpacing(4);
    railLayout->addLayout(m_railNavigation);
    railLayout->addStretch();

    auto *logoutButton = new QToolButton(rail);
    logoutButton->setObjectName(QStringLiteral("RailUtilityButton"));
    logoutButton->setToolTip(QString::fromUtf8("注销登录"));
    AppIcons::apply(logoutButton, QStringLiteral("log-out"), QString(), QColor(QStringLiteral("#aeb6c5")));
    railLayout->addWidget(logoutButton, 0, Qt::AlignHCenter);

    auto *workspace = new QWidget(central);
    auto *workspaceLayout = new QVBoxLayout(workspace);
    workspaceLayout->setContentsMargins(0, 0, 0, 0);
    workspaceLayout->setSpacing(0);

    auto *topBar = new QFrame(workspace);
    topBar->setObjectName(QStringLiteral("TopBar"));
    topBar->setFixedHeight(62);
    auto *topLayout = new QHBoxLayout(topBar);
    topLayout->setContentsMargins(20, 0, 20, 0);
    topLayout->setSpacing(12);

    auto *product = new QLabel(QStringLiteral("CHENJH MIS"), topBar);
    product->setObjectName(QStringLiteral("ProductName"));
    m_contextLabel->setObjectName(QStringLiteral("PageContext"));
    m_contextLabel->setMinimumWidth(155);

    m_pageSelector->setMinimumWidth(180);
    m_pageSelector->setMaximumWidth(250);
    m_pageSelector->setToolTip(QString::fromUtf8("切换当前模块页面"));

    m_commandSearch->setObjectName(QStringLiteral("CommandSearch"));
    m_commandSearch->setPlaceholderText(QString::fromUtf8("搜索功能页面，按回车打开"));
    m_commandSearch->addAction(AppIcons::get(QStringLiteral("search"), QColor(QStringLiteral("#737d8e"))), QLineEdit::LeadingPosition);

    auto *connectionLabel = new QLabel(QString::fromUtf8("● 数据库已连接"), topBar);
    connectionLabel->setObjectName(QStringLiteral("StatusGood"));
    auto *avatar = new QLabel(m_user.displayName.left(1), topBar);
    avatar->setObjectName(QStringLiteral("UserAvatar"));
    avatar->setAlignment(Qt::AlignCenter);
    avatar->setFixedSize(34, 34);

    auto *userMenuButton = new QToolButton(topBar);
    userMenuButton->setObjectName(QStringLiteral("ToolbarButton"));
    userMenuButton->setText(QString::fromUtf8("%1 · %2").arg(m_user.displayName, Role::label(m_user.role)));
    userMenuButton->setPopupMode(QToolButton::InstantPopup);
    auto *userMenu = new QMenu(userMenuButton);
    auto *databaseAction = userMenu->addAction(QString::fromUtf8("查看数据库连接"));
    auto *exitAction = userMenu->addAction(QString::fromUtf8("退出程序"));
    userMenuButton->setMenu(userMenu);

    topLayout->addWidget(product);
    topLayout->addWidget(m_contextLabel);
    topLayout->addWidget(m_pageSelector);
    topLayout->addWidget(m_commandSearch, 1);
    topLayout->addWidget(connectionLabel);
    topLayout->addWidget(avatar);
    topLayout->addWidget(userMenuButton);

    workspaceLayout->addWidget(topBar);
    workspaceLayout->addWidget(m_pages, 1);
    root->addWidget(rail);
    root->addWidget(workspace, 1);
    setCentralWidget(central);

    connect(logoutButton, &QToolButton::clicked, this, &MainWindow::logoutToLogin);
    connect(exitAction, &QAction::triggered, this, &MainWindow::exitApplication);
    connect(databaseAction, &QAction::triggered, this, [this]() {
        QMessageBox::information(this,
                                 QString::fromUtf8("数据库连接"),
                                 DatabaseManager::instance().connectionSummary());
    });
    connect(m_commandSearch, &QLineEdit::returnPressed, this, &MainWindow::openCommandResult);
    connect(m_pageSelector, &QComboBox::currentIndexChanged, this, [this](int) {
        const int pageIndex = m_pageSelector->currentData().toInt();
        if (pageIndex >= 0 && pageIndex < m_entries.size()) {
            navigateToPage(pageIndex);
        }
    });

    addPage(QString::fromUtf8("总览"), QString::fromUtf8("工作台"), QStringLiteral("home"), createDashboard());
    if (user.role == Role::Student) {
        addStudentPages();
    } else if (user.role == Role::Teacher) {
        addTeacherPages();
    } else {
        addAdminPages();
    }
    buildNavigation();
    navigateToPage(0);
}

void MainWindow::logoutToLogin()
{
    emit logoutRequested();
    close();
}

void MainWindow::exitApplication()
{
    qApp->quit();
}

QString MainWindow::qn(const QString &name) const
{
    return DatabaseManager::instance().qualifiedName(name);
}

QString MainWindow::sqlLiteral(const QString &value) const
{
    return QStringLiteral("'%1'").arg(QString(value).replace(QStringLiteral("'"), QStringLiteral("''")));
}

void MainWindow::addPage(const QString &module, const QString &title, const QString &icon, QWidget *page)
{
    m_entries.push_back({module, title, icon, page});
    m_pages->addWidget(page);
}

void MainWindow::buildNavigation()
{
    QStringList searchItems;
    QStringList navigationKeys;
    for (const PageEntry &entry : std::as_const(m_entries)) {
        searchItems << entry.title;
        const QString key = m_groupedNavigation ? entry.module : entry.title;
        if (!navigationKeys.contains(key)) {
            navigationKeys << key;
        }
    }

    auto *completer = new QCompleter(searchItems, m_commandSearch);
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    completer->setFilterMode(Qt::MatchContains);
    m_commandSearch->setCompleter(completer);

    for (const QString &key : navigationKeys) {
        const auto entryIt = std::find_if(m_entries.cbegin(), m_entries.cend(), [this, &key](const PageEntry &entry) {
            return (m_groupedNavigation ? entry.module : entry.title) == key;
        });
        if (entryIt == m_entries.cend()) {
            continue;
        }

        auto *button = new QToolButton(this);
        button->setObjectName(QStringLiteral("RailButton"));
        button->setCheckable(true);
        button->setToolTip(key);
        button->setProperty("navigationKey", key);
        AppIcons::apply(button, entryIt->icon, QString(), QColor(QStringLiteral("#ffffff")));
        m_railNavigation->addWidget(button, 0, Qt::AlignHCenter);
        m_railButtons.push_back(button);

        connect(button, &QToolButton::clicked, this, [this, key]() {
            if (m_groupedNavigation) {
                selectModule(key);
            } else {
                navigateToTitle(key);
            }
        });
    }
}

void MainWindow::selectModule(const QString &module)
{
    int target = -1;
    const int current = m_pages->currentIndex();
    if (current >= 0 && current < m_entries.size() && m_entries[current].module == module) {
        target = current;
    }

    m_pageSelector->blockSignals(true);
    m_pageSelector->clear();
    for (int index = 0; index < m_entries.size(); ++index) {
        if (m_entries[index].module == module) {
            m_pageSelector->addItem(m_entries[index].title, index);
            if (target < 0) {
                target = index;
            }
        }
    }
    m_pageSelector->blockSignals(false);
    if (target >= 0) {
        navigateToPage(target);
    }
}

void MainWindow::navigateToPage(int index)
{
    if (index < 0 || index >= m_entries.size()) {
        return;
    }
    m_pages->setCurrentIndex(index);
    const PageEntry &entry = m_entries[index];
    m_contextLabel->setText(QString::fromUtf8("%1 / %2").arg(entry.module, entry.title));

    for (QToolButton *button : std::as_const(m_railButtons)) {
        const QString key = button->property("navigationKey").toString();
        button->setChecked(key == (m_groupedNavigation ? entry.module : entry.title));
    }

    if (m_groupedNavigation) {
        if (m_pageSelector->count() == 0 || m_pageSelector->currentData().toInt() != index) {
            m_pageSelector->blockSignals(true);
            m_pageSelector->clear();
            for (int pageIndex = 0; pageIndex < m_entries.size(); ++pageIndex) {
                if (m_entries[pageIndex].module == entry.module) {
                    m_pageSelector->addItem(m_entries[pageIndex].title, pageIndex);
                }
            }
            const int comboIndex = m_pageSelector->findData(index);
            m_pageSelector->setCurrentIndex(comboIndex);
            m_pageSelector->blockSignals(false);
        }
        m_pageSelector->show();
    } else {
        m_pageSelector->hide();
    }
}

void MainWindow::navigateToTitle(const QString &title)
{
    navigateToPage(pageIndexForTitle(title));
}

int MainWindow::pageIndexForTitle(const QString &title) const
{
    for (int index = 0; index < m_entries.size(); ++index) {
        if (m_entries[index].title.compare(title, Qt::CaseInsensitive) == 0) {
            return index;
        }
    }
    return -1;
}

void MainWindow::openCommandResult()
{
    const QString keyword = m_commandSearch->text().trimmed();
    if (keyword.isEmpty()) {
        return;
    }
    for (int index = 0; index < m_entries.size(); ++index) {
        if (m_entries[index].title.contains(keyword, Qt::CaseInsensitive)) {
            navigateToPage(index);
            m_commandSearch->clear();
            return;
        }
    }
    m_commandSearch->selectAll();
    m_commandSearch->setToolTip(QString::fromUtf8("未找到匹配的功能页面"));
}

QWidget *MainWindow::createDashboard()
{
    auto *page = new QWidget(this);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(22, 20, 22, 22);
    layout->setSpacing(14);

    auto *heading = new QHBoxLayout;
    auto *headingText = new QVBoxLayout;
    auto *eyebrow = new QLabel(QString::fromUtf8("教务控制台"), page);
    eyebrow->setObjectName(QStringLiteral("MutedLabel"));
    auto *title = new QLabel(QString::fromUtf8("上午好，%1").arg(m_user.displayName), page);
    title->setObjectName(QStringLiteral("PageTitle"));
    headingText->addWidget(eyebrow);
    headingText->addWidget(title);
    heading->addLayout(headingText);
    heading->addStretch();

    auto *grid = new QGridLayout;
    grid->setSpacing(10);
    grid->addWidget(makeMetricCard(QString::fromUtf8("当前角色"), Role::label(m_user.role), QStringLiteral("#cf4e39"), page), 0, 0);
    grid->addWidget(makeMetricCard(QString::fromUtf8("访问范围"), accessSummary(m_user.role), QStringLiteral("#2c5c91"), page), 0, 1);
    grid->addWidget(makeMetricCard(QString::fromUtf8("数据库"), QStringLiteral("ChenjhMIS11"), QStringLiteral("#197154"), page), 0, 2);
    grid->addWidget(makeMetricCard(QString::fromUtf8("连接状态"), QString::fromUtf8("正常"), QStringLiteral("#197154"), page), 0, 3);

    auto *quickPanel = new QFrame(page);
    quickPanel->setObjectName(QStringLiteral("Panel"));
    auto *quickLayout = new QVBoxLayout(quickPanel);
    quickLayout->setContentsMargins(18, 16, 18, 18);
    quickLayout->setSpacing(12);
    auto *quickTitle = new QLabel(QString::fromUtf8("常用入口"), quickPanel);
    quickTitle->setObjectName(QStringLiteral("PanelTitle"));
    auto *buttonLayout = new QHBoxLayout;
    buttonLayout->setSpacing(8);

    QStringList shortcuts;
    if (m_user.role == Role::Admin) {
        shortcuts = {QString::fromUtf8("学生管理"), QString::fromUtf8("选课成绩"), QString::fromUtf8("用户管理"), QString::fromUtf8("学业预警")};
    } else if (m_user.role == Role::Teacher) {
        shortcuts = {QString::fromUtf8("我的任课"), QString::fromUtf8("成绩维护"), QString::fromUtf8("相关修改日志")};
    } else {
        shortcuts = {QString::fromUtf8("个人资料"), QString::fromUtf8("选课中心"), QString::fromUtf8("成绩分析"), QString::fromUtf8("个人排名")};
    }
    for (const QString &shortcut : shortcuts) {
        auto *button = new QPushButton(shortcut, quickPanel);
        AppIcons::apply(button, QStringLiteral("table"));
        connect(button, &QPushButton::clicked, this, [this, shortcut]() { navigateToTitle(shortcut); });
        buttonLayout->addWidget(button);
    }
    buttonLayout->addStretch();
    quickLayout->addWidget(quickTitle);
    quickLayout->addLayout(buttonLayout);

    auto *connectionPanel = new QFrame(page);
    connectionPanel->setObjectName(QStringLiteral("Panel"));
    auto *connectionLayout = new QHBoxLayout(connectionPanel);
    connectionLayout->setContentsMargins(18, 14, 18, 14);
    auto *connectionTitle = new QLabel(QString::fromUtf8("当前数据库连接"), connectionPanel);
    connectionTitle->setObjectName(QStringLiteral("PanelTitle"));
    auto *connectionText = new QLabel(DatabaseManager::instance().connectionSummary(), connectionPanel);
    connectionText->setObjectName(QStringLiteral("MutedLabel"));
    connectionLayout->addWidget(connectionTitle);
    connectionLayout->addWidget(connectionText, 1);

    layout->addLayout(heading);
    layout->addLayout(grid);
    layout->addWidget(quickPanel);
    layout->addWidget(connectionPanel);
    layout->addStretch();
    return page;
}

void MainWindow::addStudentPages()
{
    const QString sno = sqlLiteral(m_user.studentNo);
    addPage(QString::fromUtf8("个人中心"), QString::fromUtf8("个人资料"), QStringLiteral("user"),
            new StudentProfilePage(m_user.studentNo, this));
    addPage(QString::fromUtf8("教学运行"), QString::fromUtf8("选课中心"), QStringLiteral("book-open"),
            new CourseSelectionPage(m_user.studentNo, this));
    addPage(QString::fromUtf8("学业数据"), QString::fromUtf8("成绩分析"), QStringLiteral("chart"),
            new QueryPage(QString::fromUtf8("成绩分析"),
                          QString::fromUtf8("SELECT * FROM %1 WHERE \"学号\" = %2 ORDER BY \"学年\", \"学期\", \"课程名称\"")
                              .arg(qn(QStringLiteral("Chenjh_V_GradeAnalysis11")), sno), this));
    addPage(QString::fromUtf8("学业数据"), QString::fromUtf8("学年成绩统计"), QStringLiteral("chart"),
            new QueryPage(QString::fromUtf8("学年成绩统计"), QString::fromUtf8(R"SQL(
SELECT
    "学号",
    "姓名",
    "学年",
    ROUND(AVG("成绩"), 2) AS "学年平均成绩",
    COUNT("成绩") AS "已出成绩课程数"
FROM %1
WHERE "成绩" IS NOT NULL AND "学号" = %2
GROUP BY "学号", "姓名", "学年"
ORDER BY "学年" DESC
)SQL").arg(qn(QStringLiteral("Chenjh_V_GradeAnalysis11")), sno), this));
    addPage(QString::fromUtf8("学业数据"), QString::fromUtf8("个人排名"), QStringLiteral("table"),
            new QueryPage(QString::fromUtf8("个人排名"),
                          QString::fromUtf8("SELECT * FROM %1 WHERE \"学号\" = %2").arg(qn(QStringLiteral("Chenjh_V_StudentRank11")), sno), this));
    addPage(QString::fromUtf8("学业数据"), QString::fromUtf8("学业预警"), QStringLiteral("shield"),
            new QueryPage(QString::fromUtf8("学业预警"),
                          QString::fromUtf8("SELECT * FROM %1 WHERE \"学号\" = %2").arg(qn(QStringLiteral("Chenjh_V_AcademicWarning11")), sno), this));
}

void MainWindow::addTeacherPages()
{
    const QString tno = sqlLiteral(m_user.teacherNo);
    addPage(QString::fromUtf8("教学工作"), QString::fromUtf8("我的任课"), QStringLiteral("book-open"),
            new QueryPage(QString::fromUtf8("我的任课"),
                          QString::fromUtf8("SELECT * FROM %1 WHERE \"教师编号\" = %2 ORDER BY \"学年\" DESC, \"学期\" DESC, \"开课编号\"")
                              .arg(qn(QStringLiteral("Chenjh_V_TeacherCourse11")), tno), this));
    addPage(QString::fromUtf8("成绩工作"), QString::fromUtf8("成绩维护"), QStringLiteral("chart"), new GradeEntryPage(m_user.teacherNo, this));
    addPage(QString::fromUtf8("成绩工作"), QString::fromUtf8("相关修改日志"), QStringLiteral("history"),
            new QueryPage(QString::fromUtf8("相关修改日志"), QString::fromUtf8(R"SQL(
SELECT
    l."cjh_LogNo11" AS "日志编号", l."cjh_Sno11" AS "学号", s."cjh_Sname11" AS "姓名",
    l."cjh_OfferingNo11" AS "开课编号", l."cjh_OldScore11" AS "原成绩",
    l."cjh_NewScore11" AS "新成绩", l."cjh_OldGradeLevel11" AS "原等级",
    l."cjh_NewGradeLevel11" AS "新等级", l."cjh_OperatorTno11" AS "操作教师",
    l."cjh_ChangedAt11" AS "修改时间"
FROM %1 l
JOIN %2 toff ON l."cjh_OfferingNo11" = toff."cjh_OfferingNo11"
LEFT JOIN %3 s ON l."cjh_Sno11" = s."cjh_Sno11"
WHERE toff."cjh_Tno11" = %4
ORDER BY l."cjh_ChangedAt11" DESC
)SQL").arg(qn(QStringLiteral("Chenjh_GradeChangeLogs11")), qn(QStringLiteral("Chenjh_TeacherOfferings11")),
                         qn(QStringLiteral("Chenjh_Students11")), tno), this));
}

void MainWindow::addAdminPages()
{
    const QString basic = QString::fromUtf8("基础数据");
    addPage(basic, QString::fromUtf8("学生管理"), QStringLiteral("database"), new TablePage(QString::fromUtf8("学生管理"), QStringLiteral("Chenjh_Students11"), this));
    addPage(basic, QString::fromUtf8("教师管理"), QStringLiteral("database"), new TablePage(QString::fromUtf8("教师管理"), QStringLiteral("Chenjh_Teachers11"), this));
    addPage(basic, QString::fromUtf8("课程管理"), QStringLiteral("database"), new TablePage(QString::fromUtf8("课程管理"), QStringLiteral("Chenjh_Courses11"), this));
    addPage(basic, QString::fromUtf8("学院管理"), QStringLiteral("database"), new TablePage(QString::fromUtf8("学院管理"), QStringLiteral("Chenjh_Colleges11"), this));
    addPage(basic, QString::fromUtf8("专业管理"), QStringLiteral("database"), new TablePage(QString::fromUtf8("专业管理"), QStringLiteral("Chenjh_Majors11"), this));
    addPage(basic, QString::fromUtf8("班级管理"), QStringLiteral("database"), new TablePage(QString::fromUtf8("班级管理"), QStringLiteral("Chenjh_Classes11"), this));
    addPage(basic, QString::fromUtf8("地区管理"), QStringLiteral("database"), new TablePage(QString::fromUtf8("地区管理"), QStringLiteral("Chenjh_Regions11"), this));
    addPage(basic, QString::fromUtf8("学期管理"), QStringLiteral("database"), new TablePage(QString::fromUtf8("学期管理"), QStringLiteral("Chenjh_Terms11"), this));
    addPage(basic, QString::fromUtf8("培养方案"), QStringLiteral("database"), new TablePage(QString::fromUtf8("培养方案"), QStringLiteral("Chenjh_TrainingPlans11"), this));
    addPage(basic, QString::fromUtf8("方案课程"), QStringLiteral("database"), new TablePage(QString::fromUtf8("方案课程"), QStringLiteral("Chenjh_PlanCourses11"), this));

    const QString teaching = QString::fromUtf8("教学运行");
    addPage(teaching, QString::fromUtf8("开课记录"), QStringLiteral("book-open"), new TablePage(QString::fromUtf8("开课记录"), QStringLiteral("Chenjh_Offerings11"), this));
    addPage(teaching, QString::fromUtf8("班级开课"), QStringLiteral("book-open"), new TablePage(QString::fromUtf8("班级开课"), QStringLiteral("Chenjh_ClassOfferings11"), this));
    addPage(teaching, QString::fromUtf8("教师任课"), QStringLiteral("book-open"), new TablePage(QString::fromUtf8("教师任课"), QStringLiteral("Chenjh_TeacherOfferings11"), this));
    addPage(teaching, QString::fromUtf8("上课安排"), QStringLiteral("book-open"), new TablePage(QString::fromUtf8("上课安排"), QStringLiteral("Chenjh_Schedules11"), this));
    addPage(teaching, QString::fromUtf8("选课成绩"), QStringLiteral("book-open"), new TablePage(QString::fromUtf8("选课成绩"), QStringLiteral("Chenjh_EnrollmentGrades11"), this));

    const QString views = QString::fromUtf8("数据视图");
    addPage(views, QString::fromUtf8("学生详情视图"), QStringLiteral("table"), new QueryPage(QString::fromUtf8("学生详情视图"), QString::fromUtf8("SELECT * FROM %1").arg(qn(QStringLiteral("Chenjh_V_StudentDetail11"))), this));
    addPage(views, QString::fromUtf8("成绩明细视图"), QStringLiteral("table"), new QueryPage(QString::fromUtf8("成绩明细视图"), QString::fromUtf8("SELECT * FROM %1").arg(qn(QStringLiteral("Chenjh_V_GradeDetail11"))), this));
    addPage(views, QString::fromUtf8("教师任课视图"), QStringLiteral("table"), new QueryPage(QString::fromUtf8("教师任课视图"), QString::fromUtf8("SELECT * FROM %1").arg(qn(QStringLiteral("Chenjh_V_TeacherCourse11"))), this));
    addPage(views, QString::fromUtf8("班级开课视图"), QStringLiteral("table"), new QueryPage(QString::fromUtf8("班级开课视图"), QString::fromUtf8("SELECT * FROM %1").arg(qn(QStringLiteral("Chenjh_V_ClassOffering11"))), this));
    addPage(views, QString::fromUtf8("课程平均分"), QStringLiteral("table"), new QueryPage(QString::fromUtf8("课程平均分"), QString::fromUtf8("SELECT * FROM %1").arg(qn(QStringLiteral("Chenjh_V_CourseAverage11"))), this));
    addPage(views, QString::fromUtf8("地区学生统计"), QStringLiteral("chart"),
            new QueryPage(QString::fromUtf8("地区学生统计"), QString::fromUtf8(R"SQL(
SELECT
    r."cjh_RegionName11" AS "地区",
    COUNT(s."cjh_Sno11") AS "学生人数"
FROM %1 r
LEFT JOIN %2 s ON r."cjh_RegionNo11" = s."cjh_RegionNo11"
GROUP BY r."cjh_RegionName11"
ORDER BY "学生人数" DESC, r."cjh_RegionName11"
)SQL").arg(qn(QStringLiteral("Chenjh_Regions11")), qn(QStringLiteral("Chenjh_Students11"))), this));

    const QString analysis = QString::fromUtf8("成绩分析");
    addPage(analysis, QString::fromUtf8("成绩分析视图"), QStringLiteral("chart"), new QueryPage(QString::fromUtf8("成绩分析视图"), QString::fromUtf8("SELECT * FROM %1").arg(qn(QStringLiteral("Chenjh_V_GradeAnalysis11"))), this));
    addPage(analysis, QString::fromUtf8("学年成绩统计"), QStringLiteral("chart"),
            new QueryPage(QString::fromUtf8("学年成绩统计"), QString::fromUtf8(R"SQL(
SELECT
    "学号",
    "姓名",
    "学年",
    ROUND(AVG("成绩"), 2) AS "学年平均成绩",
    COUNT("成绩") AS "已出成绩课程数"
FROM %1
WHERE "成绩" IS NOT NULL
GROUP BY "学号", "姓名", "学年"
ORDER BY "学年" DESC, "学号"
)SQL").arg(qn(QStringLiteral("Chenjh_V_GradeAnalysis11"))), this));
    addPage(analysis, QString::fromUtf8("学生排名"), QStringLiteral("chart"), new QueryPage(QString::fromUtf8("学生排名"), QString::fromUtf8("SELECT * FROM %1 ORDER BY \"综合排名\" ASC").arg(qn(QStringLiteral("Chenjh_V_StudentRank11"))), this));
    addPage(analysis, QString::fromUtf8("学业预警"), QStringLiteral("chart"), new QueryPage(QString::fromUtf8("学业预警"), QString::fromUtf8("SELECT * FROM %1").arg(qn(QStringLiteral("Chenjh_V_AcademicWarning11"))), this));
    addPage(analysis, QString::fromUtf8("成绩修改日志"), QStringLiteral("chart"),
            new QueryPage(QString::fromUtf8("成绩修改日志"), QString::fromUtf8(R"SQL(
SELECT
    "cjh_LogNo11" AS "日志编号",
    "cjh_Sno11" AS "学号",
    "cjh_OfferingNo11" AS "开课编号",
    "cjh_OldScore11" AS "原成绩",
    "cjh_NewScore11" AS "新成绩",
    "cjh_OldGradeLevel11" AS "原等级",
    "cjh_NewGradeLevel11" AS "新等级",
    "cjh_OperatorTno11" AS "操作教师",
    "cjh_ChangeType11" AS "修改类型",
    "cjh_ChangedAt11" AS "修改时间",
    "cjh_Remark11" AS "备注"
FROM %1
ORDER BY "cjh_ChangedAt11" DESC
)SQL").arg(qn(QStringLiteral("Chenjh_GradeChangeLogs11"))), this));
    addPage(analysis, QString::fromUtf8("课程统计结果"), QStringLiteral("chart"),
            new QueryPage(QString::fromUtf8("课程统计结果"), QString::fromUtf8(R"SQL(
SELECT
    "cjh_StatNo11" AS "统计编号",
    "cjh_OfferingNo11" AS "开课编号",
    "cjh_CourseName11" AS "课程名称",
    "cjh_StudentCount11" AS "学生人数",
    "cjh_AvgScore11" AS "平均成绩",
    "cjh_MaxScore11" AS "最高成绩",
    "cjh_MinScore11" AS "最低成绩",
    "cjh_PassRate11" AS "及格率（%）",
    "cjh_CreatedAt11" AS "生成时间"
FROM %1
ORDER BY "cjh_CreatedAt11" DESC
)SQL").arg(qn(QStringLiteral("Chenjh_CourseStatisticsResult11"))), this));
    addPage(analysis, QString::fromUtf8("成绩提交管理"), QStringLiteral("shield"), new GradeSubmissionPage(m_user.username, this));

    const QString system = QString::fromUtf8("账号与系统");
    addPage(system, QString::fromUtf8("用户管理"), QStringLiteral("shield"), new AccountPage(this));
    addPage(system, QString::fromUtf8("系统维护"), QStringLiteral("shield"), createAdminMaintenancePage());
}

QWidget *MainWindow::createAdminMaintenancePage()
{
    auto *page = new QWidget(this);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(22, 20, 22, 22);
    layout->setSpacing(14);

    auto *title = new QLabel(QString::fromUtf8("系统维护"), page);
    title->setObjectName(QStringLiteral("PageTitle"));
    auto *subtitle = new QLabel(QString::fromUtf8("执行低频系统维护操作。重要操作会在提交前再次确认。"), page);
    subtitle->setObjectName(QStringLiteral("MutedLabel"));
    layout->addWidget(title);
    layout->addWidget(subtitle);

    auto addActionRow = [page, layout](const QString &name, const QString &description, const QString &buttonText) {
        auto *panel = new QFrame(page);
        panel->setObjectName(QStringLiteral("Panel"));
        auto *row = new QHBoxLayout(panel);
        row->setContentsMargins(18, 14, 18, 14);
        auto *textLayout = new QVBoxLayout;
        auto *nameLabel = new QLabel(name, panel);
        nameLabel->setObjectName(QStringLiteral("PanelTitle"));
        auto *descriptionLabel = new QLabel(description, panel);
        descriptionLabel->setObjectName(QStringLiteral("MutedLabel"));
        textLayout->addWidget(nameLabel);
        textLayout->addWidget(descriptionLabel);
        auto *button = new QPushButton(buttonText, panel);
        button->setObjectName(QStringLiteral("PrimaryButton"));
        AppIcons::apply(button, QStringLiteral("settings"), QString(), Qt::white);
        row->addLayout(textLayout, 1);
        row->addWidget(button);
        layout->addWidget(panel);
        return button;
    };

    auto *recalcButton = addActionRow(QString::fromUtf8("重新计算学生已修学分"),
                                      QString::fromUtf8("根据当前成绩记录重新汇总全部学生的已修学分。"),
                                      QString::fromUtf8("开始重算"));
    auto *resetButton = addActionRow(QString::fromUtf8("重置账号密码"),
                                     QString::fromUtf8("指定账号并设置新的登录密码。"),
                                     QString::fromUtf8("重置密码"));
    auto *enableButton = addActionRow(QString::fromUtf8("修改账号状态"),
                                      QString::fromUtf8("启用或停用指定学生、教师及管理员账号。"),
                                      QString::fromUtf8("修改状态"));
    layout->addStretch();

    connect(recalcButton, &QPushButton::clicked, this, &MainWindow::recalcAllCredits);
    connect(resetButton, &QPushButton::clicked, this, &MainWindow::resetAccountPassword);
    connect(enableButton, &QPushButton::clicked, this, &MainWindow::setAccountEnabled);
    return page;
}

void MainWindow::recalcAllCredits()
{
    if (QMessageBox::question(this, QString::fromUtf8("确认重算"), QString::fromUtf8("确定重新计算全部学生的已修学分吗？")) != QMessageBox::Yes) {
        return;
    }
    QSqlQuery query(DatabaseManager::instance().database());
    if (!query.exec(QStringLiteral("CALL %1()").arg(qn(QStringLiteral("proc_Chenjh_RecalcAllCredits11"))))) {
        QMessageBox::critical(this, QString::fromUtf8("重算失败"), query.lastError().text());
        return;
    }
    QMessageBox::information(this, QString::fromUtf8("重算完成"), QString::fromUtf8("所有学生已修学分已重新计算。"));
}

void MainWindow::resetAccountPassword()
{
    bool ok = false;
    const QString username = QInputDialog::getText(this, QString::fromUtf8("重置密码"), QString::fromUtf8("账号"), QLineEdit::Normal, QString(), &ok).trimmed();
    if (!ok || username.isEmpty()) {
        return;
    }
    const QString password = QInputDialog::getText(this, QString::fromUtf8("重置密码"), QString::fromUtf8("新密码"), QLineEdit::Password, QStringLiteral("123456"), &ok);
    if (!ok || password.isEmpty()) {
        return;
    }
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("UPDATE %1 SET \"cjh_PasswordHash11\" = ? WHERE \"cjh_Username11\" = ?")
                      .arg(qn(QStringLiteral("Chenjh_UserAccounts11"))));
    query.addBindValue(Security::passwordHash(password));
    query.addBindValue(username);
    if (!query.exec()) {
        QMessageBox::critical(this, QString::fromUtf8("重置失败"), query.lastError().text());
        return;
    }
    QMessageBox::information(this, QString::fromUtf8("重置完成"), QString::fromUtf8("账号 %1 的密码已更新。").arg(username));
}

void MainWindow::setAccountEnabled()
{
    bool ok = false;
    const QString username = QInputDialog::getText(this, QString::fromUtf8("修改账号状态"), QString::fromUtf8("账号"), QLineEdit::Normal, QString(), &ok).trimmed();
    if (!ok || username.isEmpty()) {
        return;
    }
    const QStringList choices = {QString::fromUtf8("启用"), QString::fromUtf8("停用")};
    const QString choice = QInputDialog::getItem(this, QString::fromUtf8("修改账号状态"), QString::fromUtf8("状态"), choices, 0, false, &ok);
    if (!ok) {
        return;
    }
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("UPDATE %1 SET \"cjh_IsEnabled11\" = ? WHERE \"cjh_Username11\" = ?")
                      .arg(qn(QStringLiteral("Chenjh_UserAccounts11"))));
    query.addBindValue(choice == choices.first());
    query.addBindValue(username);
    if (!query.exec()) {
        QMessageBox::critical(this, QString::fromUtf8("更新失败"), query.lastError().text());
        return;
    }
    QMessageBox::information(this, QString::fromUtf8("更新完成"), QString::fromUtf8("账号状态已更新。"));
}
