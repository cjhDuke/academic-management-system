#include "AccountPage.h"

#include "AppIcons.h"
#include "DatabaseManager.h"
#include "Security.h"

#include <QAbstractItemModel>
#include <QComboBox>
#include <QFrame>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSortFilterProxyModel>
#include <QSplitter>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QTableView>
#include <QVariant>
#include <QVBoxLayout>

class AccountFilterProxyModel : public QSortFilterProxyModel
{
public:
    explicit AccountFilterProxyModel(QObject *parent = nullptr)
        : QSortFilterProxyModel(parent)
    {
    }

    void setFilters(const QString &keyword, const QString &role, const QString &status)
    {
        m_keyword = keyword.trimmed();
        m_role = role;
        m_status = status;
        invalidateFilter();
    }

protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override
    {
        const QAbstractItemModel *model = sourceModel();
        if (!model) {
            return false;
        }
        if (!m_role.isEmpty() && model->index(sourceRow, 1, sourceParent).data().toString() != m_role) {
            return false;
        }
        if (!m_status.isEmpty() && model->index(sourceRow, 4, sourceParent).data().toString() != m_status) {
            return false;
        }
        if (m_keyword.isEmpty()) {
            return true;
        }
        for (int column = 0; column < model->columnCount(sourceParent); ++column) {
            if (model->index(sourceRow, column, sourceParent).data().toString().contains(m_keyword, Qt::CaseInsensitive)) {
                return true;
            }
        }
        return false;
    }

private:
    QString m_keyword;
    QString m_role;
    QString m_status;
};

AccountPage::AccountPage(QWidget *parent)
    : QWidget(parent)
    , m_model(new QSqlQueryModel(this))
    , m_proxy(new AccountFilterProxyModel(this))
    , m_view(new QTableView(this))
    , m_filterEdit(new QLineEdit(this))
    , m_roleCombo(new QComboBox(this))
    , m_statusCombo(new QComboBox(this))
    , m_statusLabel(new QLabel(this))
{
    m_proxy->setSourceModel(m_model);
    m_view->setModel(m_proxy);
    m_view->setAlternatingRowColors(true);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_view->verticalHeader()->setDefaultSectionSize(40);
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

    m_filterEdit->setPlaceholderText(QString::fromUtf8("输入账号、学号或教师编号"));
    m_roleCombo->addItem(QString::fromUtf8("全部角色"), QString());
    m_roleCombo->addItem(QString::fromUtf8("管理员"), QString::fromUtf8("管理员"));
    m_roleCombo->addItem(QString::fromUtf8("教师"), QString::fromUtf8("教师"));
    m_roleCombo->addItem(QString::fromUtf8("学生"), QString::fromUtf8("学生"));
    m_statusCombo->addItem(QString::fromUtf8("全部状态"), QString());
    m_statusCombo->addItem(QString::fromUtf8("启用"), QString::fromUtf8("启用"));
    m_statusCombo->addItem(QString::fromUtf8("停用"), QString::fromUtf8("停用"));
    m_statusLabel->setObjectName(QStringLiteral("MutedLabel"));
    m_statusLabel->setWordWrap(true);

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
    auto *filterTitle = new QLabel(QString::fromUtf8("账号筛选"), filterHeader);
    filterTitle->setObjectName(QStringLiteral("PanelTitle"));
    filterHeaderLayout->addWidget(filterTitle);
    filterHeaderLayout->addStretch();
    auto addLabel = [filterPanel](const QString &text) {
        auto *label = new QLabel(text, filterPanel);
        label->setObjectName(QStringLiteral("MutedLabel"));
        return label;
    };
    auto *applyButton = new QPushButton(QString::fromUtf8("应用筛选"), filterPanel);
    applyButton->setObjectName(QStringLiteral("PrimaryButton"));
    AppIcons::apply(applyButton, QStringLiteral("filter"), QString(), Qt::white);
    auto *resetFilterButton = new QPushButton(QString::fromUtf8("重置"), filterPanel);
    AppIcons::apply(resetFilterButton, QStringLiteral("rotate-ccw"));
    filterLayout->addWidget(filterHeader);
    filterLayout->addWidget(addLabel(QString::fromUtf8("关键词")));
    filterLayout->addWidget(m_filterEdit);
    filterLayout->addWidget(addLabel(QString::fromUtf8("账号角色")));
    filterLayout->addWidget(m_roleCombo);
    filterLayout->addWidget(addLabel(QString::fromUtf8("启用状态")));
    filterLayout->addWidget(m_statusCombo);
    filterLayout->addSpacing(4);
    filterLayout->addWidget(applyButton);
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
    auto *title = new QLabel(QString::fromUtf8("用户账号管理"), panelHeader);
    title->setObjectName(QStringLiteral("PanelTitle"));
    auto *refreshButton = new QPushButton(QString::fromUtf8("刷新"), panelHeader);
    auto *createButton = new QPushButton(QString::fromUtf8("新增账号"), panelHeader);
    auto *resetButton = new QPushButton(QString::fromUtf8("重置密码"), panelHeader);
    auto *enableButton = new QPushButton(QString::fromUtf8("启用"), panelHeader);
    auto *disableButton = new QPushButton(QString::fromUtf8("停用"), panelHeader);
    createButton->setObjectName(QStringLiteral("PrimaryButton"));
    disableButton->setObjectName(QStringLiteral("DangerButton"));
    AppIcons::apply(refreshButton, QStringLiteral("refresh"));
    AppIcons::apply(createButton, QStringLiteral("plus"), QString(), Qt::white);
    AppIcons::apply(resetButton, QStringLiteral("rotate-ccw"));
    AppIcons::apply(enableButton, QStringLiteral("shield"));
    AppIcons::apply(disableButton, QStringLiteral("trash"), QString(), Qt::white);
    headerLayout->addWidget(title);
    headerLayout->addStretch();
    headerLayout->addWidget(refreshButton);
    headerLayout->addWidget(createButton);
    headerLayout->addWidget(resetButton);
    headerLayout->addWidget(enableButton);
    headerLayout->addWidget(disableButton);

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
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({235, 900});
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(22, 20, 22, 22);
    layout->addWidget(splitter);

    connect(refreshButton, &QPushButton::clicked, this, &AccountPage::refresh);
    connect(createButton, &QPushButton::clicked, this, &AccountPage::createAccount);
    connect(resetButton, &QPushButton::clicked, this, &AccountPage::resetPassword);
    connect(enableButton, &QPushButton::clicked, this, &AccountPage::enableSelectedAccount);
    connect(disableButton, &QPushButton::clicked, this, &AccountPage::disableSelectedAccount);
    connect(applyButton, &QPushButton::clicked, this, &AccountPage::applyFilters);
    connect(resetFilterButton, &QPushButton::clicked, this, &AccountPage::resetFilters);
    connect(m_filterEdit, &QLineEdit::returnPressed, this, &AccountPage::applyFilters);
    refresh();
}

void AccountPage::refresh()
{
    const QString table = DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_UserAccounts11"));
    const QString sql = QString::fromUtf8(R"SQL(
SELECT
    "cjh_Username11" AS "账号",
    CASE "cjh_Role11" WHEN 'ADMIN' THEN '管理员' WHEN 'TEACHER' THEN '教师' WHEN 'STUDENT' THEN '学生' ELSE "cjh_Role11" END AS "角色",
    COALESCE("cjh_Sno11", '') AS "关联学号",
    COALESCE("cjh_Tno11", '') AS "关联教师编号",
    CASE WHEN "cjh_IsEnabled11" THEN '启用' ELSE '停用' END AS "状态",
    "cjh_CreatedAt11" AS "创建时间"
FROM %1
ORDER BY "cjh_Role11", "cjh_Username11"
)SQL").arg(table);
    m_model->setQuery(sql, DatabaseManager::instance().database());
    if (m_model->lastError().isValid()) {
        m_statusLabel->setObjectName(QStringLiteral("StatusBad"));
        m_statusLabel->setText(QString::fromUtf8("账号加载失败：%1").arg(m_model->lastError().text()));
        return;
    }
    applyFilters();
    m_view->resizeColumnsToContents();
}

void AccountPage::applyFilters()
{
    m_proxy->setFilters(m_filterEdit->text(), m_roleCombo->currentData().toString(), m_statusCombo->currentData().toString());
    m_statusLabel->setObjectName(QStringLiteral("MutedLabel"));
    m_statusLabel->setText(QString::fromUtf8("当前显示 %1 个账号，共 %2 个账号；密码哈希不在列表中展示")
                               .arg(m_proxy->rowCount()).arg(m_model->rowCount()));
}

void AccountPage::resetFilters()
{
    m_filterEdit->clear();
    m_roleCombo->setCurrentIndex(0);
    m_statusCombo->setCurrentIndex(0);
    applyFilters();
}

QString AccountPage::selectedUsername() const
{
    const QModelIndex index = m_view->currentIndex();
    if (!index.isValid()) {
        return QString();
    }
    return m_model->data(m_proxy->mapToSource(m_proxy->index(index.row(), 0))).toString();
}

void AccountPage::createAccount()
{
    bool ok = false;
    const QString username = QInputDialog::getText(this, QString::fromUtf8("新增账号"), QString::fromUtf8("账号"), QLineEdit::Normal, QString(), &ok).trimmed();
    if (!ok || username.isEmpty()) return;
    const QStringList roles = {QStringLiteral("ADMIN"), QStringLiteral("TEACHER"), QStringLiteral("STUDENT")};
    const QString role = QInputDialog::getItem(this, QString::fromUtf8("新增账号"), QString::fromUtf8("角色"), roles, 0, false, &ok);
    if (!ok) return;
    QString studentNo;
    QString teacherNo;
    if (role == QLatin1String("STUDENT")) {
        studentNo = QInputDialog::getText(this, QString::fromUtf8("新增学生账号"), QString::fromUtf8("关联学号"), QLineEdit::Normal, username, &ok).trimmed();
        if (!ok || studentNo.isEmpty()) return;
    } else if (role == QLatin1String("TEACHER")) {
        teacherNo = QInputDialog::getText(this, QString::fromUtf8("新增教师账号"), QString::fromUtf8("关联教师编号"), QLineEdit::Normal, username, &ok).trimmed();
        if (!ok || teacherNo.isEmpty()) return;
    }
    const QString password = QInputDialog::getText(this, QString::fromUtf8("新增账号"), QString::fromUtf8("初始密码"), QLineEdit::Password, QStringLiteral("123456"), &ok);
    if (!ok || password.isEmpty()) return;

    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("INSERT INTO %1 (\"cjh_Username11\", \"cjh_PasswordHash11\", \"cjh_Role11\", \"cjh_Sno11\", \"cjh_Tno11\") VALUES (?, ?, ?, ?, ?)")
                      .arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_UserAccounts11"))));
    query.addBindValue(username);
    query.addBindValue(Security::passwordHash(password));
    query.addBindValue(role);
    query.addBindValue(studentNo.isEmpty() ? QVariant() : QVariant(studentNo));
    query.addBindValue(teacherNo.isEmpty() ? QVariant() : QVariant(teacherNo));
    if (!query.exec()) {
        QMessageBox::critical(this, QString::fromUtf8("新增失败"), query.lastError().text());
        return;
    }
    refresh();
}

void AccountPage::resetPassword()
{
    const QString username = selectedUsername();
    if (username.isEmpty()) {
        QMessageBox::information(this, QString::fromUtf8("未选择账号"), QString::fromUtf8("请先在列表中选择一个账号。"));
        return;
    }
    bool ok = false;
    const QString password = QInputDialog::getText(this, QString::fromUtf8("重置密码"), QString::fromUtf8("新密码"), QLineEdit::Password, QStringLiteral("123456"), &ok);
    if (!ok || password.isEmpty()) return;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("UPDATE %1 SET \"cjh_PasswordHash11\" = ? WHERE \"cjh_Username11\" = ?")
                      .arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_UserAccounts11"))));
    query.addBindValue(Security::passwordHash(password));
    query.addBindValue(username);
    if (!query.exec()) {
        QMessageBox::critical(this, QString::fromUtf8("重置失败"), query.lastError().text());
        return;
    }
    QMessageBox::information(this, QString::fromUtf8("重置完成"), QString::fromUtf8("账号 %1 的密码已更新。").arg(username));
    refresh();
}

bool AccountPage::updateEnabled(const QString &username, bool enabled)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral("UPDATE %1 SET \"cjh_IsEnabled11\" = ? WHERE \"cjh_Username11\" = ?")
                      .arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_UserAccounts11"))));
    query.addBindValue(enabled);
    query.addBindValue(username);
    if (!query.exec()) {
        QMessageBox::critical(this, QString::fromUtf8("状态更新失败"), query.lastError().text());
        return false;
    }
    refresh();
    return true;
}

void AccountPage::enableSelectedAccount()
{
    const QString username = selectedUsername();
    if (username.isEmpty()) {
        QMessageBox::information(this, QString::fromUtf8("未选择账号"), QString::fromUtf8("请先在列表中选择一个账号。"));
        return;
    }
    updateEnabled(username, true);
}

void AccountPage::disableSelectedAccount()
{
    const QString username = selectedUsername();
    if (username.isEmpty()) {
        QMessageBox::information(this, QString::fromUtf8("未选择账号"), QString::fromUtf8("请先在列表中选择一个账号。"));
        return;
    }
    if (username == Security::defaultAdminUsername()) {
        QMessageBox::warning(this, QString::fromUtf8("不能停用默认管理员"), QString::fromUtf8("默认管理员账号用于课程设计演示，不建议停用。"));
        return;
    }
    updateEnabled(username, false);
}
