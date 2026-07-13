#include "TablePage.h"

#include "AppIcons.h"
#include "DatabaseManager.h"

#include <QComboBox>
#include <QFrame>
#include <QHeaderView>
#include <QHash>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSplitter>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlTableModel>
#include <QStyledItemDelegate>
#include <QTableView>
#include <QVBoxLayout>

namespace
{
using Choice = QPair<QString, QString>;

class ChoiceDelegate : public QStyledItemDelegate
{
public:
    ChoiceDelegate(const QList<Choice> &choices, QWidget *parent)
        : QStyledItemDelegate(parent)
        , m_choices(choices)
    {
        for (const Choice &choice : choices) {
            m_labels.insert(choice.first, choice.second);
        }
    }

    QString displayText(const QVariant &value, const QLocale &) const override
    {
        const QString key = value.toString();
        return m_labels.value(key, key);
    }

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &, const QModelIndex &) const override
    {
        auto *combo = new QComboBox(parent);
        combo->setSizeAdjustPolicy(QComboBox::AdjustToContents);
        for (const Choice &choice : m_choices) {
            combo->addItem(choice.second, choice.first);
        }
        return combo;
    }

    void setEditorData(QWidget *editor, const QModelIndex &index) const override
    {
        if (auto *combo = qobject_cast<QComboBox *>(editor)) {
            const int item = combo->findData(index.data(Qt::EditRole).toString());
            combo->setCurrentIndex(item >= 0 ? item : 0);
        }
    }

    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override
    {
        if (auto *combo = qobject_cast<QComboBox *>(editor)) {
            model->setData(index, combo->currentData(), Qt::EditRole);
        }
    }

private:
    QList<Choice> m_choices;
    QHash<QString, QString> m_labels;
};

class ManagedTableModel : public QSqlTableModel
{
public:
    ManagedTableModel(const QString &tableName, QObject *parent)
        : QSqlTableModel(parent, DatabaseManager::instance().database())
        , m_tableName(tableName)
    {
    }

    Qt::ItemFlags flags(const QModelIndex &index) const override
    {
        Qt::ItemFlags result = QSqlTableModel::flags(index);
        if (!index.isValid()) {
            return result;
        }
        const QString field = record().fieldName(index.column());
        if (m_tableName == QStringLiteral("Chenjh_Offerings11")
            && (field == QStringLiteral("cjh_GradeStatus11")
                || field == QStringLiteral("cjh_GradeSubmittedAt11")
                || field == QStringLiteral("cjh_GradeSubmittedByTno11"))) {
            result &= ~Qt::ItemIsEditable;
        }
        if (m_tableName == QStringLiteral("Chenjh_EnrollmentGrades11")
            && (field == QStringLiteral("cjh_GradeLevel11")
                || field == QStringLiteral("cjh_InputTime11")
                || field == QStringLiteral("cjh_EnteredByTno11"))) {
            result &= ~Qt::ItemIsEditable;
        }
        return result;
    }

private:
    QString m_tableName;
};
}

TablePage::TablePage(const QString &title, const QString &tableName, QWidget *parent)
    : QWidget(parent)
    , m_title(title)
    , m_tableName(tableName)
    , m_model(new ManagedTableModel(tableName, this))
    , m_view(new QTableView(this))
    , m_filterFieldCombo(new QComboBox(this))
    , m_filterEdit(new QLineEdit(this))
    , m_statusLabel(new QLabel(this))
{
    m_filterEdit->setPlaceholderText(QString::fromUtf8("输入要查找的内容"));
    m_statusLabel->setWordWrap(true);
    m_statusLabel->setObjectName(QStringLiteral("MutedLabel"));

    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_view->setModel(m_model);
    m_view->setAlternatingRowColors(true);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_view->verticalHeader()->setDefaultSectionSize(40);
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

    auto *filterPanel = new QFrame(this);
    filterPanel->setObjectName(QStringLiteral("FilterPanel"));
    filterPanel->setMinimumWidth(220);
    filterPanel->setMaximumWidth(255);
    auto *filterLayout = new QVBoxLayout(filterPanel);
    filterLayout->setContentsMargins(16, 0, 16, 16);
    filterLayout->setSpacing(10);
    auto *filterHeader = new QFrame(filterPanel);
    filterHeader->setObjectName(QStringLiteral("FilterHeader"));
    auto *filterHeaderLayout = new QHBoxLayout(filterHeader);
    filterHeaderLayout->setContentsMargins(0, 13, 0, 13);
    auto *filterTitle = new QLabel(QString::fromUtf8("筛选条件"), filterHeader);
    filterTitle->setObjectName(QStringLiteral("PanelTitle"));
    filterHeaderLayout->addWidget(filterTitle);
    filterHeaderLayout->addStretch();
    auto *fieldLabel = new QLabel(QString::fromUtf8("查找字段"), filterPanel);
    fieldLabel->setObjectName(QStringLiteral("MutedLabel"));
    auto *keywordLabel = new QLabel(QString::fromUtf8("关键词"), filterPanel);
    keywordLabel->setObjectName(QStringLiteral("MutedLabel"));
    auto *filterButton = new QPushButton(QString::fromUtf8("应用筛选"), filterPanel);
    filterButton->setObjectName(QStringLiteral("PrimaryButton"));
    AppIcons::apply(filterButton, QStringLiteral("filter"), QString(), Qt::white);
    auto *resetFilterButton = new QPushButton(QString::fromUtf8("重置"), filterPanel);
    AppIcons::apply(resetFilterButton, QStringLiteral("rotate-ccw"));
    filterLayout->addWidget(filterHeader);
    filterLayout->addWidget(fieldLabel);
    filterLayout->addWidget(m_filterFieldCombo);
    filterLayout->addSpacing(4);
    filterLayout->addWidget(keywordLabel);
    filterLayout->addWidget(m_filterEdit);
    filterLayout->addSpacing(4);
    filterLayout->addWidget(filterButton);
    filterLayout->addWidget(resetFilterButton);
    filterLayout->addStretch();

    auto *dataPanel = new QFrame(this);
    dataPanel->setObjectName(QStringLiteral("Panel"));
    auto *dataLayout = new QVBoxLayout(dataPanel);
    dataLayout->setContentsMargins(0, 0, 0, 0);
    dataLayout->setSpacing(0);
    auto *panelHeader = new QFrame(dataPanel);
    panelHeader->setObjectName(QStringLiteral("PanelHeader"));
    auto *headerLayout = new QHBoxLayout(panelHeader);
    headerLayout->setContentsMargins(16, 12, 12, 12);
    auto *titleLabel = new QLabel(title, panelHeader);
    titleLabel->setObjectName(QStringLiteral("PanelTitle"));
    auto *refreshButton = new QPushButton(QString::fromUtf8("刷新"), panelHeader);
    auto *addButton = new QPushButton(QString::fromUtf8("新增"), panelHeader);
    auto *deleteButton = new QPushButton(QString::fromUtf8("删除"), panelHeader);
    auto *saveButton = new QPushButton(QString::fromUtf8("保存"), panelHeader);
    auto *revertButton = new QPushButton(QString::fromUtf8("撤销"), panelHeader);
    saveButton->setObjectName(QStringLiteral("PrimaryButton"));
    deleteButton->setObjectName(QStringLiteral("DangerButton"));
    AppIcons::apply(refreshButton, QStringLiteral("refresh"));
    AppIcons::apply(addButton, QStringLiteral("plus"));
    AppIcons::apply(deleteButton, QStringLiteral("trash"), QString(), Qt::white);
    AppIcons::apply(saveButton, QStringLiteral("save"), QString(), Qt::white);
    AppIcons::apply(revertButton, QStringLiteral("rotate-ccw"));
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(refreshButton);
    headerLayout->addWidget(addButton);
    headerLayout->addWidget(deleteButton);
    headerLayout->addWidget(saveButton);
    headerLayout->addWidget(revertButton);

    auto *statusStrip = new QFrame(dataPanel);
    statusStrip->setObjectName(QStringLiteral("StatusStrip"));
    auto *statusLayout = new QHBoxLayout(statusStrip);
    statusLayout->setContentsMargins(14, 8, 14, 8);
    statusLayout->addWidget(m_statusLabel);
    dataLayout->addWidget(panelHeader);
    dataLayout->addWidget(m_view, 1);
    dataLayout->addWidget(statusStrip);

    auto *splitter = new QSplitter(Qt::Horizontal, this);
    splitter->setChildrenCollapsible(false);
    splitter->addWidget(filterPanel);
    splitter->addWidget(dataPanel);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({235, 900});
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(22, 20, 22, 22);
    layout->addWidget(splitter);

    connect(refreshButton, &QPushButton::clicked, this, &TablePage::refresh);
    connect(addButton, &QPushButton::clicked, this, &TablePage::addRow);
    connect(deleteButton, &QPushButton::clicked, this, &TablePage::removeSelectedRows);
    connect(saveButton, &QPushButton::clicked, this, &TablePage::submitChanges);
    connect(revertButton, &QPushButton::clicked, this, &TablePage::revertChanges);
    connect(filterButton, &QPushButton::clicked, this, &TablePage::applyFilter);
    connect(resetFilterButton, &QPushButton::clicked, this, &TablePage::resetFilter);
    connect(m_filterEdit, &QLineEdit::returnPressed, this, &TablePage::applyFilter);
    refresh();
}

bool TablePage::selectWithCandidateNames(QString *errorMessage)
{
    const QString quotedTable = QStringLiteral("\"%1\"").arg(m_tableName);
    const QStringList candidates = {DatabaseManager::instance().qualifiedName(m_tableName), quotedTable, m_tableName};
    for (const QString &candidate : candidates) {
        m_model->setTable(candidate);
        m_model->setFilter(buildFilterExpression());
        if (m_model->select()) {
            return true;
        }
    }
    if (errorMessage) {
        *errorMessage = m_model->lastError().text();
    }
    return false;
}

void TablePage::refresh()
{
    QString error;
    if (!selectWithCandidateNames(&error)) {
        m_statusLabel->setObjectName(QStringLiteral("StatusBad"));
        m_statusLabel->setText(QString::fromUtf8("加载失败：%1").arg(error));
        return;
    }
    applyChineseHeaders();
    configureDelegates();
    populateFilterFields();
    m_statusLabel->setObjectName(QStringLiteral("MutedLabel"));
    m_statusLabel->setText(QString::fromUtf8("当前显示 %1 条记录，修改后请点击保存").arg(m_model->rowCount()));
    m_view->resizeColumnsToContents();
}

void TablePage::configureDelegates()
{
    const QSqlRecord record = m_model->record();
    auto install = [this, &record](const QString &field, const QList<Choice> &choices) {
        const int column = record.indexOf(field);
        if (column < 0 || choices.isEmpty()) {
            return;
        }
        auto *previous = dynamic_cast<ChoiceDelegate *>(m_view->itemDelegateForColumn(column));
        m_view->setItemDelegateForColumn(column, new ChoiceDelegate(choices, m_view));
        if (previous) {
            previous->deleteLater();
        }
    };
    auto lookup = [](const QString &sql, bool allowEmpty = false) {
        QList<Choice> choices;
        if (allowEmpty) {
            choices.append({QString(), QString::fromUtf8("（未设置）")});
        }
        QSqlQuery query(DatabaseManager::instance().database());
        if (query.exec(sql)) {
            while (query.next()) {
                choices.append({query.value(0).toString(), query.value(1).toString()});
            }
        }
        return choices;
    };
    auto fixedChoices = [](const QStringList &values) {
        QList<Choice> choices;
        for (const QString &value : values) {
            choices.append({value, value});
        }
        return choices;
    };

    const QString courses = DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Courses11"));
    const QString terms = DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Terms11"));
    const QString offerings = DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Offerings11"));
    const QString teachers = DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Teachers11"));
    const QString classes = DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Classes11"));
    const QString students = DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Students11"));

    const QList<Choice> courseChoices = lookup(QString::fromUtf8(
        "SELECT \"cjh_CourseNo11\", \"cjh_CourseNo11\" || '｜' || \"cjh_CourseName11\" FROM %1 ORDER BY \"cjh_CourseNo11\"").arg(courses));
    const QList<Choice> termChoices = lookup(QString::fromUtf8(
        "SELECT \"cjh_TermNo11\", \"cjh_TermNo11\" || '｜' || \"cjh_AcademicYear11\" || ' 第' || CAST(\"cjh_TermOrder11\" AS TEXT) || '学期' FROM %1 ORDER BY \"cjh_AcademicYear11\", \"cjh_TermOrder11\"").arg(terms));
    const QList<Choice> offeringChoices = lookup(QString::fromUtf8(
        "SELECT o.\"cjh_OfferingNo11\", o.\"cjh_OfferingNo11\" || '｜' || c.\"cjh_CourseName11\" || '｜' || t.\"cjh_AcademicYear11\" || ' 第' || CAST(t.\"cjh_TermOrder11\" AS TEXT) || '学期' "
        "FROM %1 o JOIN %2 c ON c.\"cjh_CourseNo11\"=o.\"cjh_CourseNo11\" JOIN %3 t ON t.\"cjh_TermNo11\"=o.\"cjh_TermNo11\" ORDER BY o.\"cjh_OfferingNo11\"")
                                                      .arg(offerings, courses, terms));
    const QList<Choice> teacherChoices = lookup(QString::fromUtf8(
        "SELECT \"cjh_Tno11\", \"cjh_Tno11\" || '｜' || \"cjh_Tname11\" FROM %1 ORDER BY \"cjh_Tno11\"").arg(teachers));
    const QList<Choice> nullableTeacherChoices = [&teacherChoices] {
        QList<Choice> choices = {{QString(), QString::fromUtf8("（未设置）")}};
        choices.append(teacherChoices);
        return choices;
    }();
    const QList<Choice> classChoices = lookup(QString::fromUtf8(
        "SELECT \"cjh_ClassNo11\", \"cjh_ClassNo11\" || '｜' || \"cjh_ClassName11\" FROM %1 ORDER BY \"cjh_ClassNo11\"").arg(classes));
    const QList<Choice> studentChoices = lookup(QString::fromUtf8(
        "SELECT \"cjh_Sno11\", \"cjh_Sno11\" || '｜' || \"cjh_Sname11\" FROM %1 ORDER BY \"cjh_Sno11\"").arg(students));

    if (m_tableName == QStringLiteral("Chenjh_Offerings11")) {
        install(QStringLiteral("cjh_CourseNo11"), courseChoices);
        install(QStringLiteral("cjh_TermNo11"), termChoices);
        install(QStringLiteral("cjh_OpenType11"), fixedChoices({QString::fromUtf8("必修课"), QString::fromUtf8("选修课"), QString::fromUtf8("公共课")}));
        install(QStringLiteral("cjh_OfferingStatus11"), fixedChoices({QString::fromUtf8("计划中"), QString::fromUtf8("开放选课"), QString::fromUtf8("已结束"), QString::fromUtf8("已取消")}));
        install(QStringLiteral("cjh_GradeSubmittedByTno11"), nullableTeacherChoices);
    } else if (m_tableName == QStringLiteral("Chenjh_ClassOfferings11")) {
        install(QStringLiteral("cjh_ClassNo11"), classChoices);
        install(QStringLiteral("cjh_OfferingNo11"), offeringChoices);
    } else if (m_tableName == QStringLiteral("Chenjh_TeacherOfferings11")) {
        install(QStringLiteral("cjh_Tno11"), teacherChoices);
        install(QStringLiteral("cjh_OfferingNo11"), offeringChoices);
        install(QStringLiteral("cjh_TeacherRole11"), fixedChoices({QString::fromUtf8("主讲"), QString::fromUtf8("辅导"), QString::fromUtf8("实验")}));
    } else if (m_tableName == QStringLiteral("Chenjh_Schedules11")) {
        install(QStringLiteral("cjh_OfferingNo11"), offeringChoices);
        install(QStringLiteral("cjh_Weekday11"), {{QStringLiteral("1"), QString::fromUtf8("星期一")},
                                                   {QStringLiteral("2"), QString::fromUtf8("星期二")},
                                                   {QStringLiteral("3"), QString::fromUtf8("星期三")},
                                                   {QStringLiteral("4"), QString::fromUtf8("星期四")},
                                                   {QStringLiteral("5"), QString::fromUtf8("星期五")},
                                                   {QStringLiteral("6"), QString::fromUtf8("星期六")},
                                                   {QStringLiteral("7"), QString::fromUtf8("星期日")}});
    } else if (m_tableName == QStringLiteral("Chenjh_EnrollmentGrades11")) {
        install(QStringLiteral("cjh_Sno11"), studentChoices);
        install(QStringLiteral("cjh_OfferingNo11"), offeringChoices);
        install(QStringLiteral("cjh_EnteredByTno11"), nullableTeacherChoices);
    }
}

QString TablePage::fieldLabel(const QString &fieldName) const
{
    static const QHash<QString, QString> labels = {
        {QStringLiteral("cjh_CollegeNo11"), QString::fromUtf8("学院编号")}, {QStringLiteral("cjh_CollegeName11"), QString::fromUtf8("学院名称")},
        {QStringLiteral("cjh_OfficeLocation11"), QString::fromUtf8("办公地点")}, {QStringLiteral("cjh_MajorNo11"), QString::fromUtf8("专业编号")},
        {QStringLiteral("cjh_MajorName11"), QString::fromUtf8("专业名称")}, {QStringLiteral("cjh_MajorType11"), QString::fromUtf8("专业类型")},
        {QStringLiteral("cjh_GraduationReq11"), QString::fromUtf8("毕业要求")}, {QStringLiteral("cjh_ClassNo11"), QString::fromUtf8("班级编号")},
        {QStringLiteral("cjh_ClassName11"), QString::fromUtf8("班级名称")}, {QStringLiteral("cjh_Grade11"), QString::fromUtf8("年级")},
        {QStringLiteral("cjh_RegionNo11"), QString::fromUtf8("地区编号")}, {QStringLiteral("cjh_RegionName11"), QString::fromUtf8("地区名称")},
        {QStringLiteral("cjh_Sno11"), QString::fromUtf8("学号")}, {QStringLiteral("cjh_Sname11"), QString::fromUtf8("学生姓名")},
        {QStringLiteral("cjh_Sex11"), QString::fromUtf8("性别")}, {QStringLiteral("cjh_Age11"), QString::fromUtf8("年龄")},
        {QStringLiteral("cjh_Hometown11"), QString::fromUtf8("生源所在地")}, {QStringLiteral("cjh_TotalCredits11"), QString::fromUtf8("已修学分")},
        {QStringLiteral("cjh_Phone11"), QString::fromUtf8("联系电话")}, {QStringLiteral("cjh_Address11"), QString::fromUtf8("联系地址")},
        {QStringLiteral("cjh_Tno11"), QString::fromUtf8("教师编号")}, {QStringLiteral("cjh_Tname11"), QString::fromUtf8("教师姓名")},
        {QStringLiteral("cjh_Title11"), QString::fromUtf8("职称")}, {QStringLiteral("cjh_Phone11"), QString::fromUtf8("联系电话")},
        {QStringLiteral("cjh_CourseNo11"), QString::fromUtf8("课程编号")}, {QStringLiteral("cjh_CourseName11"), QString::fromUtf8("课程名称")},
        {QStringLiteral("cjh_Credits11"), QString::fromUtf8("学分")}, {QStringLiteral("cjh_Hours11"), QString::fromUtf8("学时")},
        {QStringLiteral("cjh_AssessmentType11"), QString::fromUtf8("考核方式")}, {QStringLiteral("cjh_PlanNo11"), QString::fromUtf8("方案编号")},
        {QStringLiteral("cjh_PlanName11"), QString::fromUtf8("方案名称")}, {QStringLiteral("cjh_ApplicableGrade11"), QString::fromUtf8("适用年级")},
        {QStringLiteral("cjh_SchoolLength11"), QString::fromUtf8("学制")}, {QStringLiteral("cjh_CourseNature11"), QString::fromUtf8("课程性质")},
        {QStringLiteral("cjh_SuggestedTerm11"), QString::fromUtf8("建议学期")}, {QStringLiteral("cjh_IsCore11"), QString::fromUtf8("是否核心课")},
        {QStringLiteral("cjh_TermNo11"), QString::fromUtf8("学期编号")}, {QStringLiteral("cjh_AcademicYear11"), QString::fromUtf8("学年")},
        {QStringLiteral("cjh_TermOrder11"), QString::fromUtf8("学期")}, {QStringLiteral("cjh_OfferingNo11"), QString::fromUtf8("开课编号")},
        {QStringLiteral("cjh_OpenType11"), QString::fromUtf8("开课类型")}, {QStringLiteral("cjh_CapacityLimit11"), QString::fromUtf8("容量上限")},
        {QStringLiteral("cjh_OfferingStatus11"), QString::fromUtf8("开课状态")}, {QStringLiteral("cjh_GradeStatus11"), QString::fromUtf8("成绩状态")},
        {QStringLiteral("cjh_GradeSubmittedAt11"), QString::fromUtf8("成绩提交时间")}, {QStringLiteral("cjh_GradeSubmittedByTno11"), QString::fromUtf8("成绩提交教师")},
        {QStringLiteral("cjh_TeacherRole11"), QString::fromUtf8("教师角色")},
        {QStringLiteral("cjh_WorkloadRatio11"), QString::fromUtf8("工作量比例")}, {QStringLiteral("cjh_ScheduleNo11"), QString::fromUtf8("安排编号")},
        {QStringLiteral("cjh_Weekday11"), QString::fromUtf8("星期")}, {QStringLiteral("cjh_StartPeriod11"), QString::fromUtf8("起始节次")},
        {QStringLiteral("cjh_EndPeriod11"), QString::fromUtf8("结束节次")}, {QStringLiteral("cjh_ClassroomNo11"), QString::fromUtf8("教室编号")},
        {QStringLiteral("cjh_EnrollTime11"), QString::fromUtf8("选课时间")}, {QStringLiteral("cjh_Score11"), QString::fromUtf8("成绩")},
        {QStringLiteral("cjh_GradeLevel11"), QString::fromUtf8("等级成绩")}, {QStringLiteral("cjh_InputTime11"), QString::fromUtf8("成绩录入时间")},
        {QStringLiteral("cjh_EnteredByTno11"), QString::fromUtf8("录入教师")}, {QStringLiteral("cjh_Username11"), QString::fromUtf8("账号")},
        {QStringLiteral("cjh_PasswordHash11"), QString::fromUtf8("密码哈希")}, {QStringLiteral("cjh_Role11"), QString::fromUtf8("角色")},
        {QStringLiteral("cjh_IsEnabled11"), QString::fromUtf8("是否启用")}, {QStringLiteral("cjh_CreatedAt11"), QString::fromUtf8("创建时间")},
    };
    return labels.value(fieldName, fieldName);
}

void TablePage::applyChineseHeaders()
{
    const QSqlRecord record = m_model->record();
    for (int column = 0; column < record.count(); ++column) {
        m_model->setHeaderData(column, Qt::Horizontal, fieldLabel(record.fieldName(column)));
    }
}

void TablePage::populateFilterFields()
{
    const QString previous = m_filterFieldCombo->currentData().toString();
    m_filterFieldCombo->blockSignals(true);
    m_filterFieldCombo->clear();
    m_filterFieldCombo->addItem(QString::fromUtf8("全部字段"), QString());
    const QSqlRecord record = m_model->record();
    for (int column = 0; column < record.count(); ++column) {
        const QString field = record.fieldName(column);
        m_filterFieldCombo->addItem(fieldLabel(field), field);
    }
    const int previousIndex = m_filterFieldCombo->findData(previous);
    m_filterFieldCombo->setCurrentIndex(previousIndex >= 0 ? previousIndex : 0);
    m_filterFieldCombo->blockSignals(false);
}

QString TablePage::buildFilterExpression() const
{
    const QString keyword = m_filterEdit->text().trimmed();
    if (keyword.isEmpty()) {
        return QString();
    }
    const QString escapedKeyword = QString(keyword).replace(QStringLiteral("'"), QStringLiteral("''"));
    auto fieldExpression = [&escapedKeyword](const QString &field) {
        return QStringLiteral("CAST(\"%1\" AS TEXT) LIKE '%%2%'").arg(field, escapedKeyword);
    };
    const QString selectedField = m_filterFieldCombo->currentData().toString();
    if (!selectedField.isEmpty()) {
        return fieldExpression(selectedField);
    }
    QStringList expressions;
    const QSqlRecord record = m_model->record();
    for (int column = 0; column < record.count(); ++column) {
        expressions << fieldExpression(record.fieldName(column));
    }
    return expressions.isEmpty() ? QString() : QStringLiteral("(%1)").arg(expressions.join(QStringLiteral(" OR ")));
}

void TablePage::addRow()
{
    const int row = m_model->rowCount();
    if (!m_model->insertRow(row)) {
        QMessageBox::warning(this, QString::fromUtf8("新增失败"), m_model->lastError().text());
        return;
    }
    m_view->selectRow(row);
}

void TablePage::removeSelectedRows()
{
    const QModelIndexList selected = m_view->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::information(this, QString::fromUtf8("未选择记录"), QString::fromUtf8("请先选择要删除的行。"));
        return;
    }
    if (QMessageBox::question(this, QString::fromUtf8("确认删除"), QString::fromUtf8("确定删除选中的 %1 行吗？").arg(selected.size())) != QMessageBox::Yes) {
        return;
    }
    for (const QModelIndex &index : selected) {
        m_model->removeRow(index.row());
    }
}

void TablePage::submitChanges()
{
    if (!m_model->submitAll()) {
        QMessageBox::critical(this, QString::fromUtf8("保存失败"), m_model->lastError().text());
        m_model->revertAll();
        refresh();
        return;
    }
    refresh();
}

void TablePage::revertChanges()
{
    m_model->revertAll();
    refresh();
}

void TablePage::applyFilter()
{
    m_model->setFilter(buildFilterExpression());
    refresh();
}

void TablePage::resetFilter()
{
    m_filterFieldCombo->setCurrentIndex(0);
    m_filterEdit->clear();
    applyFilter();
}
