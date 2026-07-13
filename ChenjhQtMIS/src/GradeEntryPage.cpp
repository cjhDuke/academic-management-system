#include "GradeEntryPage.h"

#include "AppIcons.h"
#include "DatabaseManager.h"
#include "SqlUtils.h"

#include <QAbstractItemModel>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFrame>
#include <QHash>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPersistentModelIndex>
#include <QPushButton>
#include <QSplitter>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QStyledItemDelegate>
#include <QTableView>
#include <QTabWidget>
#include <QTimer>
#include <QVBoxLayout>

namespace
{
constexpr int scoreColumn = 4;
constexpr int scoreColumnWidth = 120;

class ScoreDelegate : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &, const QModelIndex &index) const override
    {
        if (index.column() != scoreColumn) {
            return nullptr;
        }
        auto *editor = new QDoubleSpinBox(parent);
        editor->setRange(0, 100);
        editor->setDecimals(2);
        editor->setSingleStep(1);
        editor->setFrame(false);
        return editor;
    }

    void setEditorData(QWidget *editor, const QModelIndex &index) const override
    {
        if (auto *spin = qobject_cast<QDoubleSpinBox *>(editor)) {
            spin->setValue(index.data(Qt::EditRole).toDouble());
            spin->selectAll();
        }
    }

    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override
    {
        if (auto *spin = qobject_cast<QDoubleSpinBox *>(editor)) {
            model->setData(index, spin->value(), Qt::EditRole);
        }
    }
};
}

class EditableGradeModel : public QSqlQueryModel
{
public:
    explicit EditableGradeModel(QObject *parent = nullptr)
        : QSqlQueryModel(parent)
    {
    }

    Qt::ItemFlags flags(const QModelIndex &index) const override
    {
        Qt::ItemFlags result = QSqlQueryModel::flags(index);
        if (m_editable && index.isValid() && index.column() == scoreColumn) {
            result |= Qt::ItemIsEditable;
        }
        return result;
    }

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override
    {
        if (index.isValid() && index.column() == scoreColumn && m_pendingScores.contains(index.row())
            && (role == Qt::DisplayRole || role == Qt::EditRole)) {
            return m_pendingScores.value(index.row());
        }
        return QSqlQueryModel::data(index, role);
    }

    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override
    {
        if (!index.isValid() || index.column() != scoreColumn || role != Qt::EditRole) {
            return false;
        }
        bool ok = false;
        const double score = value.toDouble(&ok);
        if (!ok || score < 0 || score > 100) {
            return false;
        }
        m_pendingScores.insert(index.row(), score);
        emit dataChanged(index, index, {Qt::DisplayRole, Qt::EditRole});
        return true;
    }

    double pendingScore(int row) const
    {
        return m_pendingScores.value(row, QSqlQueryModel::data(index(row, scoreColumn), Qt::EditRole).toDouble());
    }

    void clearPendingScores()
    {
        m_pendingScores.clear();
    }

    void setEditable(bool editable)
    {
        m_editable = editable;
    }

private:
    QHash<int, double> m_pendingScores;
    bool m_editable = true;
};

GradeEntryPage::GradeEntryPage(const QString &teacherNo, QWidget *parent)
    : QWidget(parent)
    , m_teacherNo(teacherNo)
    , m_offeringCombo(new QComboBox(this))
    , m_gradeView(new QTableView(this))
    , m_statisticsView(new QTableView(this))
    , m_gradeModel(new EditableGradeModel(this))
    , m_statisticsModel(new QSqlQueryModel(this))
    , m_statusLabel(new QLabel(this))
    , m_gradeStatusLabel(new QLabel(this))
    , m_instructionLabel(new QLabel(QString::fromUtf8("双击成绩单元格即可录入或修改"), this))
    , m_submitButton(new QPushButton(QString::fromUtf8("提交成绩"), this))
{
    m_statusLabel->setWordWrap(true);
    m_statusLabel->setObjectName(QStringLiteral("MutedLabel"));

    m_gradeView->setModel(m_gradeModel);
    m_gradeView->setItemDelegateForColumn(scoreColumn, new ScoreDelegate(m_gradeView));
    m_gradeView->setAlternatingRowColors(true);
    m_gradeView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_gradeView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_gradeView->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed | QAbstractItemView::SelectedClicked);
    m_gradeView->verticalHeader()->setDefaultSectionSize(40);
    m_gradeView->horizontalHeader()->setStretchLastSection(true);
    m_gradeView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

    m_statisticsView->setModel(m_statisticsModel);
    m_statisticsView->setAlternatingRowColors(true);
    m_statisticsView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_statisticsView->verticalHeader()->setDefaultSectionSize(40);
    m_statisticsView->horizontalHeader()->setStretchLastSection(true);
    m_statisticsView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

    m_offeringCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_offeringCombo->setMinimumContentsLength(18);

    auto *controlPanel = new QFrame(this);
    controlPanel->setObjectName(QStringLiteral("FilterPanel"));
    controlPanel->setMinimumWidth(240);
    controlPanel->setMaximumWidth(280);
    auto *controlLayout = new QVBoxLayout(controlPanel);
    controlLayout->setContentsMargins(16, 0, 16, 16);
    controlLayout->setSpacing(10);
    auto *controlHeader = new QFrame(controlPanel);
    controlHeader->setObjectName(QStringLiteral("FilterHeader"));
    auto *controlHeaderLayout = new QHBoxLayout(controlHeader);
    controlHeaderLayout->setContentsMargins(0, 13, 0, 13);
    auto *controlTitle = new QLabel(QString::fromUtf8("课程选择"), controlHeader);
    controlTitle->setObjectName(QStringLiteral("PanelTitle"));
    controlHeaderLayout->addWidget(controlTitle);
    controlHeaderLayout->addStretch();

    auto *offeringLabel = new QLabel(QString::fromUtf8("开课记录"), controlPanel);
    offeringLabel->setObjectName(QStringLiteral("MutedLabel"));
    auto *teacherLabel = new QLabel(QString::fromUtf8("当前教师"), controlPanel);
    teacherLabel->setObjectName(QStringLiteral("MutedLabel"));
    auto *teacherValue = new QLabel(teacherNo, controlPanel);
    teacherValue->setObjectName(QStringLiteral("PanelTitle"));
    auto *gradeStatusTitle = new QLabel(QString::fromUtf8("成绩状态"), controlPanel);
    gradeStatusTitle->setObjectName(QStringLiteral("MutedLabel"));
    m_gradeStatusLabel->setObjectName(QStringLiteral("PanelTitle"));
    auto *tip = new QLabel(QString::fromUtf8("双击右侧表格中的“成绩”单元格，输入 0–100 后按回车。系统将立即保存，并重新生成等级成绩、录入时间和修改日志。"), controlPanel);
    tip->setObjectName(QStringLiteral("MutedLabel"));
    tip->setWordWrap(true);
    controlLayout->addWidget(controlHeader);
    controlLayout->addWidget(offeringLabel);
    controlLayout->addWidget(m_offeringCombo);
    controlLayout->addSpacing(8);
    controlLayout->addWidget(teacherLabel);
    controlLayout->addWidget(teacherValue);
    controlLayout->addSpacing(8);
    controlLayout->addWidget(gradeStatusTitle);
    controlLayout->addWidget(m_gradeStatusLabel);
    controlLayout->addSpacing(8);
    controlLayout->addWidget(tip);
    controlLayout->addStretch();

    auto *dataPanel = new QFrame(this);
    dataPanel->setObjectName(QStringLiteral("Panel"));
    auto *dataLayout = new QVBoxLayout(dataPanel);
    dataLayout->setContentsMargins(0, 0, 0, 0);
    dataLayout->setSpacing(0);
    auto *panelHeader = new QFrame(dataPanel);
    panelHeader->setObjectName(QStringLiteral("PanelHeader"));
    auto *panelHeaderLayout = new QHBoxLayout(panelHeader);
    panelHeaderLayout->setContentsMargins(16, 12, 12, 12);
    auto *headingLayout = new QVBoxLayout;
    auto *titleLabel = new QLabel(QString::fromUtf8("课程成绩与统计"), panelHeader);
    titleLabel->setObjectName(QStringLiteral("PanelTitle"));
    m_instructionLabel->setObjectName(QStringLiteral("MutedLabel"));
    headingLayout->addWidget(titleLabel);
    headingLayout->addWidget(m_instructionLabel);
    auto *refreshButton = new QPushButton(QString::fromUtf8("刷新课程"), panelHeader);
    auto *statsButton = new QPushButton(QString::fromUtf8("生成统计"), panelHeader);
    statsButton->setObjectName(QStringLiteral("PrimaryButton"));
    m_submitButton->setObjectName(QStringLiteral("PrimaryButton"));
    AppIcons::apply(refreshButton, QStringLiteral("refresh"));
    AppIcons::apply(statsButton, QStringLiteral("chart"), QString(), Qt::white);
    AppIcons::apply(m_submitButton, QStringLiteral("save"), QString(), Qt::white);
    panelHeaderLayout->addLayout(headingLayout);
    panelHeaderLayout->addStretch();
    panelHeaderLayout->addWidget(refreshButton);
    panelHeaderLayout->addWidget(statsButton);
    panelHeaderLayout->addWidget(m_submitButton);

    auto *tabs = new QTabWidget(dataPanel);
    auto *gradeTab = new QWidget(tabs);
    auto *gradeLayout = new QVBoxLayout(gradeTab);
    gradeLayout->setContentsMargins(0, 0, 0, 0);
    gradeLayout->addWidget(m_gradeView);
    auto *statisticsTab = new QWidget(tabs);
    auto *statisticsLayout = new QVBoxLayout(statisticsTab);
    statisticsLayout->setContentsMargins(0, 0, 0, 0);
    statisticsLayout->addWidget(m_statisticsView);
    tabs->addTab(gradeTab, QString::fromUtf8("学生成绩"));
    tabs->addTab(statisticsTab, QString::fromUtf8("课程统计"));

    auto *statusStrip = new QFrame(dataPanel);
    statusStrip->setObjectName(QStringLiteral("StatusStrip"));
    auto *statusLayout = new QHBoxLayout(statusStrip);
    statusLayout->setContentsMargins(14, 8, 14, 8);
    statusLayout->addWidget(m_statusLabel);
    dataLayout->addWidget(panelHeader);
    dataLayout->addWidget(tabs, 1);
    dataLayout->addWidget(statusStrip);

    auto *splitter = new QSplitter(Qt::Horizontal, this);
    splitter->setChildrenCollapsible(false);
    splitter->addWidget(controlPanel);
    splitter->addWidget(dataPanel);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({255, 900});
    auto *splitLayout = new QVBoxLayout(this);
    splitLayout->setContentsMargins(22, 20, 22, 22);
    splitLayout->addWidget(splitter);

    connect(refreshButton, &QPushButton::clicked, this, &GradeEntryPage::loadOfferings);
    connect(m_offeringCombo, &QComboBox::currentIndexChanged, this, &GradeEntryPage::refreshGrades);
    connect(statsButton, &QPushButton::clicked, this, &GradeEntryPage::generateStatistics);
    connect(m_submitButton, &QPushButton::clicked, this, &GradeEntryPage::submitGrades);
    connect(m_gradeModel, &QAbstractItemModel::dataChanged, this,
            [this](const QModelIndex &topLeft, const QModelIndex &, const QList<int> &) {
                if (m_saving || topLeft.column() != scoreColumn) {
                    return;
                }
                const QPersistentModelIndex editedIndex(topLeft);
                QTimer::singleShot(0, this, [this, editedIndex]() {
                    if (editedIndex.isValid()) {
                        saveEditedGrade(editedIndex);
                    }
                });
            });

    loadOfferings();
}

QString GradeEntryPage::currentOfferingNo() const
{
    return m_offeringCombo->currentData().toString();
}

QString GradeEntryPage::currentTeacherNo() const
{
    return m_teacherNo;
}

QString GradeEntryPage::currentGradeStatus() const
{
    return m_offeringCombo->currentData(Qt::UserRole + 1).toString();
}

void GradeEntryPage::loadOfferings()
{
    const QString previousOffering = currentOfferingNo();
    m_offeringCombo->clear();
    QSqlQuery query(DatabaseManager::instance().database());
    QString sql = QString::fromUtf8(R"SQL(
SELECT
    o."cjh_OfferingNo11", c."cjh_CourseName11", term."cjh_AcademicYear11",
    term."cjh_TermOrder11", COALESCE(toff."cjh_TeacherRole11", ''), o."cjh_GradeStatus11"
FROM %1 o
JOIN %2 c ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
JOIN %3 term ON o."cjh_TermNo11" = term."cjh_TermNo11"
LEFT JOIN %4 toff ON o."cjh_OfferingNo11" = toff."cjh_OfferingNo11"
)SQL").arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Offerings11")),
           DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Courses11")),
           DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Terms11")),
           DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_TeacherOfferings11")));
    if (!m_teacherNo.isEmpty()) {
        sql += QStringLiteral(" WHERE toff.\"cjh_Tno11\" = ? ");
    }
    sql += QStringLiteral(" ORDER BY term.\"cjh_AcademicYear11\" DESC, term.\"cjh_TermOrder11\" DESC, o.\"cjh_OfferingNo11\"");
    query.prepare(sql);
    if (!m_teacherNo.isEmpty()) {
        query.addBindValue(m_teacherNo);
    }
    if (!query.exec()) {
        m_statusLabel->setText(QString::fromUtf8("任课课程加载失败：%1").arg(query.lastError().text()));
        return;
    }
    while (query.next()) {
        const QString offeringNo = query.value(0).toString();
        m_offeringCombo->addItem(QString::fromUtf8("%1 | %2 | %3 第%4学期 | %5 | %6")
                                     .arg(offeringNo, query.value(1).toString(), query.value(2).toString(),
                                          query.value(3).toString(), query.value(4).toString(), query.value(5).toString()),
                                 offeringNo);
        m_offeringCombo->setItemData(m_offeringCombo->count() - 1, query.value(5), Qt::UserRole + 1);
    }
    const int previousIndex = m_offeringCombo->findData(previousOffering);
    if (previousIndex >= 0) {
        m_offeringCombo->setCurrentIndex(previousIndex);
    }
    refreshGrades();
}

void GradeEntryPage::refreshGrades()
{
    const QString offeringNo = currentOfferingNo();
    if (offeringNo.isEmpty()) {
        m_gradeModel->clear();
        m_statisticsModel->clear();
        m_statusLabel->setText(QString::fromUtf8("当前教师没有可维护的任课课程。"));
        return;
    }
    const bool editable = currentGradeStatus() != QString::fromUtf8("已提交");
    m_gradeModel->setEditable(editable);
    m_gradeView->setEditTriggers(editable
                                     ? QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed | QAbstractItemView::SelectedClicked
                                     : QAbstractItemView::NoEditTriggers);
    m_submitButton->setEnabled(editable);
    m_gradeStatusLabel->setText(editable ? QString::fromUtf8("草稿，可编辑") : QString::fromUtf8("已提交，已锁定"));
    m_instructionLabel->setText(editable ? QString::fromUtf8("双击成绩单元格即可录入或修改")
                                         : QString::fromUtf8("成绩已提交；管理员退回后才能继续修改"));

    const QString escapedOfferingNo = QString(offeringNo).replace(QStringLiteral("'"), QStringLiteral("''"));
    const QString gradeSql = QString::fromUtf8(R"SQL(
SELECT
    eg."cjh_Sno11" AS "学号", s."cjh_Sname11" AS "姓名",
    eg."cjh_OfferingNo11" AS "开课编号", c."cjh_CourseName11" AS "课程名称",
    eg."cjh_Score11" AS "成绩", eg."cjh_GradeLevel11" AS "等级成绩",
    eg."cjh_InputTime11" AS "录入时间", eg."cjh_EnteredByTno11" AS "录入教师",
    CASE WHEN eg."cjh_Score11" IS NULL THEN NULL
         ELSE RANK() OVER (ORDER BY eg."cjh_Score11" DESC NULLS LAST) END AS "课程排名",
    ROUND(AVG(eg."cjh_Score11") OVER (), 2) AS "课程平均分"
FROM %1 eg
JOIN %2 s ON eg."cjh_Sno11" = s."cjh_Sno11"
JOIN %3 o ON eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
JOIN %4 c ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
WHERE eg."cjh_OfferingNo11" = '%5'
ORDER BY eg."cjh_Sno11"
)SQL").arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_EnrollmentGrades11")),
           DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Students11")),
           DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Offerings11")),
           DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Courses11")), escapedOfferingNo);
    m_gradeModel->clearPendingScores();
    m_gradeModel->setQuery(gradeSql, DatabaseManager::instance().database());
    if (m_gradeModel->lastError().isValid()) {
        m_statusLabel->setText(QString::fromUtf8("成绩加载失败：%1").arg(m_gradeModel->lastError().text()));
        return;
    }
    m_gradeView->resizeColumnsToContents();
    m_gradeView->horizontalHeader()->setSectionResizeMode(scoreColumn, QHeaderView::Fixed);
    m_gradeView->setColumnWidth(scoreColumn, scoreColumnWidth);

    const QString statsSql = QString::fromUtf8(R"SQL(
SELECT
    "cjh_OfferingNo11" AS "开课编号", "cjh_CourseName11" AS "课程名称",
    "cjh_StudentCount11" AS "参考人数", "cjh_AvgScore11" AS "平均分",
    "cjh_MaxScore11" AS "最高分", "cjh_MinScore11" AS "最低分",
    "cjh_PassRate11" AS "及格率百分比", "cjh_CreatedAt11" AS "统计时间"
FROM %1
WHERE "cjh_OfferingNo11" = '%2'
ORDER BY "cjh_StatNo11" DESC
)SQL").arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_CourseStatisticsResult11")), escapedOfferingNo);
    m_statisticsModel->setQuery(statsSql, DatabaseManager::instance().database());
    m_statisticsView->resizeColumnsToContents();
    if (!m_saving) {
        m_statusLabel->setText(editable
                                   ? QString::fromUtf8("已加载 %1 名学生。完成全部成绩后可提交并锁定。").arg(m_gradeModel->rowCount())
                                   : QString::fromUtf8("已加载 %1 名学生；课程成绩已提交并锁定。").arg(m_gradeModel->rowCount()));
    }
}

void GradeEntryPage::saveEditedGrade(const QModelIndex &index)
{
    if (!index.isValid() || index.column() != scoreColumn || currentOfferingNo().isEmpty()
        || currentGradeStatus() == QString::fromUtf8("已提交")) {
        return;
    }
    const int row = index.row();
    const QString studentNo = m_gradeModel->data(m_gradeModel->index(row, 0)).toString();
    const QString offeringNo = m_gradeModel->data(m_gradeModel->index(row, 2)).toString();
    const QString teacherNo = currentTeacherNo();
    const double score = m_gradeModel->pendingScore(row);
    if (studentNo.isEmpty() || offeringNo.isEmpty() || teacherNo.isEmpty()) {
        refreshGrades();
        QMessageBox::warning(this, QString::fromUtf8("成绩保存失败"), QString::fromUtf8("当前行缺少学号、开课编号或教师编号。"));
        return;
    }

    m_saving = true;
    const QString sql = SqlUtils::procedureCall(
        DatabaseManager::instance().qualifiedName(QStringLiteral("proc_Chenjh_Innov_RecordGrade11")),
        {SqlUtils::quotedLiteral(studentNo), SqlUtils::quotedLiteral(offeringNo),
         QString::number(score, 'f', 2), SqlUtils::quotedLiteral(teacherNo)});
    QSqlQuery query(DatabaseManager::instance().database());
    if (!query.exec(sql)) {
        m_saving = false;
        refreshGrades();
        QMessageBox::critical(this,
                              QString::fromUtf8("成绩保存失败"),
                              QString::fromUtf8("数据库拒绝保存：\n%1").arg(query.lastError().text()));
        return;
    }

    refreshGrades();
    for (int resultRow = 0; resultRow < m_gradeModel->rowCount(); ++resultRow) {
        if (m_gradeModel->data(m_gradeModel->index(resultRow, 0)).toString() == studentNo) {
            m_gradeView->selectRow(resultRow);
            m_gradeView->scrollTo(m_gradeModel->index(resultRow, scoreColumn));
            break;
        }
    }
    m_statusLabel->setText(QString::fromUtf8("已保存 %1 的成绩 %2，等级成绩、录入时间和学分数据已刷新。")
                               .arg(studentNo, QString::number(score, 'f', 2)));
    m_saving = false;
}

void GradeEntryPage::generateStatistics()
{
    const QString offeringNo = currentOfferingNo();
    if (offeringNo.isEmpty()) {
        QMessageBox::information(this, QString::fromUtf8("未选择课程"), QString::fromUtf8("请先选择开课记录。"));
        return;
    }
    const QString sql = SqlUtils::procedureCall(
        DatabaseManager::instance().qualifiedName(QStringLiteral("proc_Chenjh_Innov_CourseStatistics11")),
        {SqlUtils::quotedLiteral(offeringNo)});
    QSqlQuery query(DatabaseManager::instance().database());
    if (!query.exec(sql)) {
        QMessageBox::critical(this, QString::fromUtf8("统计失败"), query.lastError().text());
        return;
    }
    refreshGrades();
    m_statusLabel->setText(QString::fromUtf8("课程统计已生成并刷新。"));
}

void GradeEntryPage::submitGrades()
{
    const QString offeringNo = currentOfferingNo();
    if (offeringNo.isEmpty()) {
        QMessageBox::information(this, QString::fromUtf8("未选择课程"), QString::fromUtf8("请先选择开课记录。"));
        return;
    }
    if (QMessageBox::question(this, QString::fromUtf8("确认提交成绩"),
                              QString::fromUtf8("提交后成绩将锁定，只能由管理员退回。确定提交 %1 吗？").arg(offeringNo)) != QMessageBox::Yes) {
        return;
    }
    const QString sql = SqlUtils::procedureCall(
        DatabaseManager::instance().qualifiedName(QStringLiteral("proc_Chenjh_SubmitGrades11")),
        {SqlUtils::quotedLiteral(currentTeacherNo()), SqlUtils::quotedLiteral(offeringNo)});
    QSqlQuery query(DatabaseManager::instance().database());
    if (!query.exec(sql)) {
        QMessageBox::critical(this, QString::fromUtf8("提交失败"), query.lastError().text());
        return;
    }
    loadOfferings();
    QMessageBox::information(this, QString::fromUtf8("提交成功"), QString::fromUtf8("课程成绩已提交并锁定。"));
}
