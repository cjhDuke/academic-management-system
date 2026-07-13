#include "GradeSubmissionPage.h"

#include "AppIcons.h"
#include "DatabaseManager.h"
#include "SqlUtils.h"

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
#include <QVBoxLayout>

GradeSubmissionPage::GradeSubmissionPage(const QString &adminUsername, QWidget *parent)
    : QWidget(parent)
    , m_adminUsername(adminUsername)
    , m_view(new QTableView(this))
    , m_model(new QSqlQueryModel(this))
    , m_statusLabel(new QLabel(this))
{
    m_view->setModel(m_model);
    m_view->setAlternatingRowColors(true);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_view->setSortingEnabled(true);
    m_view->verticalHeader()->setDefaultSectionSize(40);
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

    auto *panel = new QFrame(this);
    panel->setObjectName(QStringLiteral("Panel"));
    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    auto *header = new QFrame(panel);
    header->setObjectName(QStringLiteral("PanelHeader"));
    auto *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(16, 12, 12, 12);
    auto *title = new QLabel(QString::fromUtf8("成绩提交管理"), header);
    title->setObjectName(QStringLiteral("PanelTitle"));
    auto *refreshButton = new QPushButton(QString::fromUtf8("刷新"), header);
    auto *reopenButton = new QPushButton(QString::fromUtf8("退回并重新开放"), header);
    reopenButton->setObjectName(QStringLiteral("PrimaryButton"));
    AppIcons::apply(refreshButton, QStringLiteral("refresh"));
    AppIcons::apply(reopenButton, QStringLiteral("rotate-ccw"), QString(), Qt::white);
    headerLayout->addWidget(title);
    headerLayout->addStretch();
    headerLayout->addWidget(refreshButton);
    headerLayout->addWidget(reopenButton);
    m_statusLabel->setObjectName(QStringLiteral("MutedLabel"));
    auto *status = new QFrame(panel);
    status->setObjectName(QStringLiteral("StatusStrip"));
    auto *statusLayout = new QHBoxLayout(status);
    statusLayout->setContentsMargins(14, 8, 14, 8);
    statusLayout->addWidget(m_statusLabel);
    layout->addWidget(header);
    layout->addWidget(m_view, 1);
    layout->addWidget(status);
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(22, 20, 22, 22);
    root->addWidget(panel);

    connect(refreshButton, &QPushButton::clicked, this, &GradeSubmissionPage::refresh);
    connect(reopenButton, &QPushButton::clicked, this, &GradeSubmissionPage::reopenSelected);
    refresh();
}

void GradeSubmissionPage::refresh()
{
    const QString sql = QString::fromUtf8(R"SQL(
SELECT o."cjh_OfferingNo11" AS "开课编号", c."cjh_CourseName11" AS "课程名称",
       t."cjh_AcademicYear11" AS "学年", t."cjh_TermOrder11" AS "学期",
       o."cjh_GradeStatus11" AS "成绩状态", o."cjh_GradeSubmittedAt11" AS "提交时间",
       o."cjh_GradeSubmittedByTno11" AS "提交教师", COUNT(eg."cjh_Sno11") AS "选课人数",
       SUM(CASE WHEN eg."cjh_Sno11" IS NOT NULL AND eg."cjh_Score11" IS NULL THEN 1 ELSE 0 END) AS "未录成绩人数"
FROM %1 o JOIN %2 c ON c."cjh_CourseNo11" = o."cjh_CourseNo11"
JOIN %3 t ON t."cjh_TermNo11" = o."cjh_TermNo11"
LEFT JOIN %4 eg ON eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
GROUP BY o."cjh_OfferingNo11", c."cjh_CourseName11", t."cjh_AcademicYear11", t."cjh_TermOrder11",
         o."cjh_GradeStatus11", o."cjh_GradeSubmittedAt11", o."cjh_GradeSubmittedByTno11"
ORDER BY t."cjh_AcademicYear11" DESC, t."cjh_TermOrder11" DESC, o."cjh_OfferingNo11"
)SQL").arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Offerings11")),
            DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Courses11")),
            DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Terms11")),
            DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_EnrollmentGrades11")));
    m_model->setQuery(sql, DatabaseManager::instance().database());
    m_view->resizeColumnsToContents();
    m_statusLabel->setText(m_model->lastError().isValid()
                               ? QString::fromUtf8("加载失败：%1").arg(m_model->lastError().text())
                               : QString::fromUtf8("共 %1 条开课记录；只有已提交成绩需要退回。 ").arg(m_model->rowCount()));
}

void GradeSubmissionPage::reopenSelected()
{
    const QModelIndex index = m_view->currentIndex();
    if (!index.isValid()) {
        QMessageBox::information(this, QString::fromUtf8("未选择课程"), QString::fromUtf8("请先选择一条开课记录。"));
        return;
    }
    const QString offeringNo = m_model->data(m_model->index(index.row(), 0)).toString();
    const QString status = m_model->data(m_model->index(index.row(), 4)).toString();
    if (status != QString::fromUtf8("已提交")) {
        QMessageBox::information(this, QString::fromUtf8("无需退回"), QString::fromUtf8("该课程成绩仍处于草稿状态。"));
        return;
    }
    if (QMessageBox::question(this, QString::fromUtf8("确认退回成绩"),
                              QString::fromUtf8("退回后任课教师可以再次修改 %1 的成绩，确定继续吗？").arg(offeringNo)) != QMessageBox::Yes) {
        return;
    }
    QSqlQuery query(DatabaseManager::instance().database());
    const QString sql = SqlUtils::procedureCall(DatabaseManager::instance().qualifiedName(QStringLiteral("proc_Chenjh_ReopenGrades11")),
                                                 {SqlUtils::quotedLiteral(m_adminUsername), SqlUtils::quotedLiteral(offeringNo)});
    if (!query.exec(sql)) {
        QMessageBox::critical(this, QString::fromUtf8("退回失败"), query.lastError().text());
        return;
    }
    refresh();
}

