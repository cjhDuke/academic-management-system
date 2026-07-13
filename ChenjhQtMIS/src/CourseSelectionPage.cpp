#include "CourseSelectionPage.h"

#include "AppIcons.h"
#include "DatabaseManager.h"
#include "SqlUtils.h"

#include <QComboBox>
#include <QFrame>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QTableView>
#include <QTabWidget>
#include <QVBoxLayout>

CourseSelectionPage::CourseSelectionPage(const QString &studentNo, QWidget *parent)
    : QWidget(parent)
    , m_studentNo(studentNo)
    , m_termCombo(new QComboBox(this))
    , m_availableView(new QTableView(this))
    , m_selectedView(new QTableView(this))
    , m_availableModel(new QSqlQueryModel(this))
    , m_selectedModel(new QSqlQueryModel(this))
    , m_statusLabel(new QLabel(this))
{
    for (QTableView *view : {m_availableView, m_selectedView}) {
        view->setAlternatingRowColors(true);
        view->setSelectionBehavior(QAbstractItemView::SelectRows);
        view->setSelectionMode(QAbstractItemView::SingleSelection);
        view->setEditTriggers(QAbstractItemView::NoEditTriggers);
        view->setSortingEnabled(true);
        view->verticalHeader()->setDefaultSectionSize(40);
        view->horizontalHeader()->setStretchLastSection(true);
        view->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    }
    m_availableView->setModel(m_availableModel);
    m_selectedView->setModel(m_selectedModel);

    auto *panel = new QFrame(this);
    panel->setObjectName(QStringLiteral("Panel"));
    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    auto *header = new QFrame(panel);
    header->setObjectName(QStringLiteral("PanelHeader"));
    auto *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(16, 12, 12, 12);
    auto *title = new QLabel(QString::fromUtf8("选课中心"), header);
    title->setObjectName(QStringLiteral("PanelTitle"));
    auto *termLabel = new QLabel(QString::fromUtf8("学期"), header);
    termLabel->setObjectName(QStringLiteral("MutedLabel"));
    auto *refreshButton = new QPushButton(QString::fromUtf8("刷新"), header);
    auto *enrollButton = new QPushButton(QString::fromUtf8("选中课程"), header);
    auto *dropButton = new QPushButton(QString::fromUtf8("退选课程"), header);
    enrollButton->setObjectName(QStringLiteral("PrimaryButton"));
    dropButton->setObjectName(QStringLiteral("DangerButton"));
    AppIcons::apply(refreshButton, QStringLiteral("refresh"));
    AppIcons::apply(enrollButton, QStringLiteral("plus"), QString(), Qt::white);
    AppIcons::apply(dropButton, QStringLiteral("trash"), QString(), Qt::white);
    headerLayout->addWidget(title);
    headerLayout->addStretch();
    headerLayout->addWidget(termLabel);
    headerLayout->addWidget(m_termCombo);
    headerLayout->addWidget(refreshButton);
    headerLayout->addWidget(enrollButton);
    headerLayout->addWidget(dropButton);

    auto *tabs = new QTabWidget(panel);
    tabs->addTab(m_availableView, QString::fromUtf8("可选课程"));
    tabs->addTab(m_selectedView, QString::fromUtf8("已选课程"));
    m_statusLabel->setObjectName(QStringLiteral("MutedLabel"));
    m_statusLabel->setWordWrap(true);
    auto *status = new QFrame(panel);
    status->setObjectName(QStringLiteral("StatusStrip"));
    auto *statusLayout = new QHBoxLayout(status);
    statusLayout->setContentsMargins(14, 8, 14, 8);
    statusLayout->addWidget(m_statusLabel);
    layout->addWidget(header);
    layout->addWidget(tabs, 1);
    layout->addWidget(status);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(22, 20, 22, 22);
    root->addWidget(panel);

    connect(refreshButton, &QPushButton::clicked, this, &CourseSelectionPage::refresh);
    connect(enrollButton, &QPushButton::clicked, this, &CourseSelectionPage::enrollSelected);
    connect(dropButton, &QPushButton::clicked, this, &CourseSelectionPage::dropSelected);
    connect(m_termCombo, &QComboBox::currentIndexChanged, this, &CourseSelectionPage::refresh);
    loadTerms();
}

void CourseSelectionPage::loadTerms()
{
    m_termCombo->blockSignals(true);
    m_termCombo->clear();
    QSqlQuery query(DatabaseManager::instance().database());
    query.exec(QString::fromUtf8("SELECT \"cjh_TermNo11\", \"cjh_AcademicYear11\", \"cjh_TermOrder11\" FROM %1 ORDER BY \"cjh_AcademicYear11\" DESC, \"cjh_TermOrder11\" DESC")
                   .arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Terms11"))));
    while (query.next()) {
        m_termCombo->addItem(QString::fromUtf8("%1 第%2学期").arg(query.value(1).toString(), query.value(2).toString()), query.value(0));
    }
    QSqlQuery activeTermQuery(DatabaseManager::instance().database());
    activeTermQuery.exec(QString::fromUtf8(R"SQL(
SELECT o."cjh_TermNo11"
FROM %1 o JOIN %2 t ON t."cjh_TermNo11" = o."cjh_TermNo11"
WHERE o."cjh_OfferingStatus11" = '开放选课'
  AND (o."cjh_OpenType11" <> '必修课' OR EXISTS (
      SELECT 1 FROM %3 s JOIN %4 co ON co."cjh_ClassNo11" = s."cjh_ClassNo11"
      WHERE s."cjh_Sno11" = %5 AND co."cjh_OfferingNo11" = o."cjh_OfferingNo11"))
ORDER BY t."cjh_AcademicYear11" DESC, t."cjh_TermOrder11" DESC
LIMIT 1
)SQL")
                             .arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Offerings11")),
                                  DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Terms11")),
                                  DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Students11")),
                                  DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_ClassOfferings11")),
                                  SqlUtils::quotedLiteral(m_studentNo)));
    if (activeTermQuery.next()) {
        const int activeIndex = m_termCombo->findData(activeTermQuery.value(0));
        if (activeIndex >= 0) {
            m_termCombo->setCurrentIndex(activeIndex);
        }
    }
    m_termCombo->blockSignals(false);
    refresh();
}

void CourseSelectionPage::refresh()
{
    const QString termNo = m_termCombo->currentData().toString();
    if (termNo.isEmpty()) {
        return;
    }
    const QString sno = SqlUtils::quotedLiteral(m_studentNo);
    const QString term = SqlUtils::quotedLiteral(termNo);
    const QString availableSql = QString::fromUtf8(R"SQL(
SELECT o."cjh_OfferingNo11" AS "开课编号", c."cjh_CourseName11" AS "课程名称",
       o."cjh_OpenType11" AS "课程类型", c."cjh_Credits11" AS "学分",
       o."cjh_CapacityLimit11" AS "容量", COUNT(eg."cjh_Sno11") AS "已选人数",
       o."cjh_CapacityLimit11" - COUNT(eg."cjh_Sno11") AS "剩余名额"
FROM %1 o JOIN %2 c ON c."cjh_CourseNo11" = o."cjh_CourseNo11"
LEFT JOIN %3 eg ON eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
WHERE o."cjh_TermNo11" = %4 AND o."cjh_OfferingStatus11" = '开放选课'
  AND NOT EXISTS (SELECT 1 FROM %3 mine WHERE mine."cjh_Sno11" = %5 AND mine."cjh_OfferingNo11" = o."cjh_OfferingNo11")
  AND (o."cjh_OpenType11" <> '必修课' OR EXISTS (
      SELECT 1 FROM %6 s JOIN %7 co ON co."cjh_ClassNo11" = s."cjh_ClassNo11"
      WHERE s."cjh_Sno11" = %5 AND co."cjh_OfferingNo11" = o."cjh_OfferingNo11"))
GROUP BY o."cjh_OfferingNo11", c."cjh_CourseName11", o."cjh_OpenType11", c."cjh_Credits11", o."cjh_CapacityLimit11"
ORDER BY c."cjh_CourseName11"
)SQL").arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Offerings11")),
            DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Courses11")),
            DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_EnrollmentGrades11")), term, sno,
            DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Students11")),
            DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_ClassOfferings11")));
    m_availableModel->setQuery(availableSql, DatabaseManager::instance().database());

    const QString selectedSql = QString::fromUtf8(R"SQL(
SELECT o."cjh_OfferingNo11" AS "开课编号", c."cjh_CourseName11" AS "课程名称",
       o."cjh_OpenType11" AS "课程类型", c."cjh_Credits11" AS "学分",
       eg."cjh_EnrollTime11" AS "选课时间", eg."cjh_Score11" AS "成绩",
       o."cjh_OfferingStatus11" AS "选课状态", o."cjh_GradeStatus11" AS "成绩状态"
FROM %1 eg JOIN %2 o ON o."cjh_OfferingNo11" = eg."cjh_OfferingNo11"
JOIN %3 c ON c."cjh_CourseNo11" = o."cjh_CourseNo11"
WHERE eg."cjh_Sno11" = %4 AND o."cjh_TermNo11" = %5
ORDER BY c."cjh_CourseName11"
)SQL").arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_EnrollmentGrades11")),
            DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Offerings11")),
            DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Courses11")), sno, term);
    m_selectedModel->setQuery(selectedSql, DatabaseManager::instance().database());
    m_availableView->resizeColumnsToContents();
    m_selectedView->resizeColumnsToContents();
    if (m_availableModel->lastError().isValid() || m_selectedModel->lastError().isValid()) {
        m_statusLabel->setText(QString::fromUtf8("选课数据加载失败：%1 %2")
                                   .arg(m_availableModel->lastError().text(), m_selectedModel->lastError().text()));
    } else if (m_availableModel->rowCount() > 0) {
        m_statusLabel->setText(QString::fromUtf8("可选 %1 门，已选 %2 门。选中课程后点击“选中课程”；系统会再次检查容量和时间冲突。")
                                   .arg(m_availableModel->rowCount()).arg(m_selectedModel->rowCount()));
    } else {
        QSqlQuery reasonQuery(DatabaseManager::instance().database());
        reasonQuery.exec(QString::fromUtf8(R"SQL(
SELECT COUNT(*),
       SUM(CASE WHEN EXISTS (SELECT 1 FROM %1 eg WHERE eg."cjh_Sno11"=%2 AND eg."cjh_OfferingNo11"=o."cjh_OfferingNo11") THEN 1 ELSE 0 END),
       SUM(CASE WHEN o."cjh_OpenType11"='必修课' AND NOT EXISTS (
           SELECT 1 FROM %3 s JOIN %4 co ON co."cjh_ClassNo11"=s."cjh_ClassNo11"
           WHERE s."cjh_Sno11"=%2 AND co."cjh_OfferingNo11"=o."cjh_OfferingNo11") THEN 1 ELSE 0 END)
FROM %5 o WHERE o."cjh_TermNo11"=%6 AND o."cjh_OfferingStatus11"='开放选课'
)SQL")
                             .arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_EnrollmentGrades11")), sno,
                                  DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Students11")),
                                  DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_ClassOfferings11")),
                                  DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Offerings11")), term));
        int openCount = 0;
        int enrolledCount = 0;
        int classMismatchCount = 0;
        if (reasonQuery.next()) {
            openCount = reasonQuery.value(0).toInt();
            enrolledCount = reasonQuery.value(1).toInt();
            classMismatchCount = reasonQuery.value(2).toInt();
        }
        m_statusLabel->setText(QString::fromUtf8("本学期开放 %1 门：已选 %2 门，另有 %3 门必修课不面向你的班级；当前没有新的可选课程。可切换到“已选课程”查看结果。")
                                   .arg(openCount).arg(enrolledCount).arg(classMismatchCount));
    }
}

QString CourseSelectionPage::selectedOffering(QTableView *view, QSqlQueryModel *model) const
{
    const QModelIndex index = view->currentIndex();
    return index.isValid() ? model->data(model->index(index.row(), 0)).toString() : QString();
}

void CourseSelectionPage::enrollSelected()
{
    const QString offeringNo = selectedOffering(m_availableView, m_availableModel);
    if (offeringNo.isEmpty()) {
        QMessageBox::information(this, QString::fromUtf8("未选择课程"), QString::fromUtf8("请在可选课程表中选择一门课程。"));
        return;
    }
    QSqlQuery query(DatabaseManager::instance().database());
    const QString sql = SqlUtils::procedureCall(DatabaseManager::instance().qualifiedName(QStringLiteral("proc_Chenjh_StudentEnroll11")),
                                                 {SqlUtils::quotedLiteral(m_studentNo), SqlUtils::quotedLiteral(offeringNo)});
    if (!query.exec(sql)) {
        QMessageBox::critical(this, QString::fromUtf8("选课失败"), query.lastError().text());
        return;
    }
    refresh();
}

void CourseSelectionPage::dropSelected()
{
    const QString offeringNo = selectedOffering(m_selectedView, m_selectedModel);
    if (offeringNo.isEmpty()) {
        QMessageBox::information(this, QString::fromUtf8("未选择课程"), QString::fromUtf8("请在已选课程表中选择一门课程。"));
        return;
    }
    if (QMessageBox::question(this, QString::fromUtf8("确认退选"), QString::fromUtf8("确定退选开课记录 %1 吗？").arg(offeringNo)) != QMessageBox::Yes) {
        return;
    }
    QSqlQuery query(DatabaseManager::instance().database());
    const QString sql = SqlUtils::procedureCall(DatabaseManager::instance().qualifiedName(QStringLiteral("proc_Chenjh_StudentDrop11")),
                                                 {SqlUtils::quotedLiteral(m_studentNo), SqlUtils::quotedLiteral(offeringNo)});
    if (!query.exec(sql)) {
        QMessageBox::critical(this, QString::fromUtf8("退选失败"), query.lastError().text());
        return;
    }
    refresh();
}
