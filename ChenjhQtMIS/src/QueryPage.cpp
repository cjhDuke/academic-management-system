#include "QueryPage.h"

#include "AppIcons.h"
#include "DatabaseManager.h"
#include "FilterUtils.h"

#include <QComboBox>
#include <QFrame>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSortFilterProxyModel>
#include <QSplitter>
#include <QSqlError>
#include <QSqlQueryModel>
#include <QStyle>
#include <QTableView>
#include <QToolButton>
#include <QVBoxLayout>

QueryPage::QueryPage(const QString &title, const QString &sql, QWidget *parent)
    : QWidget(parent)
    , m_title(title)
    , m_sql(sql)
    , m_model(new QSqlQueryModel(this))
    , m_proxy(new QSortFilterProxyModel(this))
    , m_view(new QTableView(this))
    , m_filterFieldCombo(new QComboBox(this))
    , m_filterEdit(new QLineEdit(this))
    , m_statusLabel(new QLabel(this))
    , m_refreshButton(new QPushButton(QString::fromUtf8("刷新"), this))
{
    m_proxy->setSourceModel(m_model);
    m_proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_proxy->setFilterKeyColumn(-1);

    m_view->setModel(m_proxy);
    m_view->setAlternatingRowColors(true);
    m_view->setSortingEnabled(true);
    m_view->sortByColumn(-1, Qt::AscendingOrder);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_view->verticalHeader()->setDefaultSectionSize(40);
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

    m_filterEdit->setPlaceholderText(QString::fromUtf8("输入要查找的内容"));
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
    auto *filterTitle = new QLabel(QString::fromUtf8("筛选条件"), filterHeader);
    filterTitle->setObjectName(QStringLiteral("PanelTitle"));
    filterHeaderLayout->addWidget(filterTitle);
    filterHeaderLayout->addStretch();

    auto *fieldLabel = new QLabel(QString::fromUtf8("查找字段"), filterPanel);
    fieldLabel->setObjectName(QStringLiteral("MutedLabel"));
    auto *keywordLabel = new QLabel(QString::fromUtf8("关键词"), filterPanel);
    keywordLabel->setObjectName(QStringLiteral("MutedLabel"));
    auto *applyButton = new QPushButton(QString::fromUtf8("应用筛选"), filterPanel);
    applyButton->setObjectName(QStringLiteral("PrimaryButton"));
    AppIcons::apply(applyButton, QStringLiteral("filter"), QString(), Qt::white);
    auto *resetButton = new QPushButton(QString::fromUtf8("重置"), filterPanel);
    AppIcons::apply(resetButton, QStringLiteral("rotate-ccw"));

    filterLayout->addWidget(filterHeader);
    filterLayout->addWidget(fieldLabel);
    filterLayout->addWidget(m_filterFieldCombo);
    filterLayout->addSpacing(4);
    filterLayout->addWidget(keywordLabel);
    filterLayout->addWidget(m_filterEdit);
    filterLayout->addSpacing(4);
    filterLayout->addWidget(applyButton);
    filterLayout->addWidget(resetButton);
    filterLayout->addStretch();

    auto *dataPanel = new QFrame(this);
    dataPanel->setObjectName(QStringLiteral("Panel"));
    auto *dataLayout = new QVBoxLayout(dataPanel);
    dataLayout->setContentsMargins(0, 0, 0, 0);
    dataLayout->setSpacing(0);

    auto *panelHeader = new QFrame(dataPanel);
    panelHeader->setObjectName(QStringLiteral("PanelHeader"));
    auto *panelHeaderLayout = new QHBoxLayout(panelHeader);
    panelHeaderLayout->setContentsMargins(16, 12, 12, 12);
    auto *titleLabel = new QLabel(title, panelHeader);
    titleLabel->setObjectName(QStringLiteral("PanelTitle"));
    m_refreshButton->setObjectName(QStringLiteral("GhostButton"));
    AppIcons::apply(m_refreshButton, QStringLiteral("refresh"));
    panelHeaderLayout->addWidget(titleLabel);
    panelHeaderLayout->addStretch();
    panelHeaderLayout->addWidget(m_refreshButton);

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

    connect(m_refreshButton, &QPushButton::clicked, this, &QueryPage::refresh);
    connect(applyButton, &QPushButton::clicked, this, &QueryPage::applyFilter);
    connect(resetButton, &QPushButton::clicked, this, &QueryPage::resetFilter);
    connect(m_filterEdit, &QLineEdit::returnPressed, this, &QueryPage::applyFilter);
    refresh();
}

void QueryPage::setSql(const QString &sql)
{
    m_sql = sql;
    refresh();
}

void QueryPage::refresh()
{
    m_model->setQuery(m_sql, DatabaseManager::instance().database());
    if (m_model->lastError().isValid()) {
        m_statusLabel->setObjectName(QStringLiteral("StatusBad"));
        m_statusLabel->setText(QString::fromUtf8("查询失败：%1").arg(m_model->lastError().text()));
        m_statusLabel->style()->unpolish(m_statusLabel);
        m_statusLabel->style()->polish(m_statusLabel);
        return;
    }
    populateFilterFields();
    applyFilter();
    m_view->resizeColumnsToContents();
}

void QueryPage::applyFilter()
{
    m_proxy->setFilterKeyColumn(FilterUtils::proxyColumnForField(currentHeaders(), m_filterFieldCombo->currentText()));
    m_proxy->setFilterFixedString(m_filterEdit->text().trimmed());
    updateStatus();
}

void QueryPage::resetFilter()
{
    m_filterFieldCombo->setCurrentIndex(0);
    m_filterEdit->clear();
    applyFilter();
}

QStringList QueryPage::currentHeaders() const
{
    QStringList headers;
    for (int column = 0; column < m_model->columnCount(); ++column) {
        headers << m_model->headerData(column, Qt::Horizontal).toString();
    }
    return headers;
}

void QueryPage::populateFilterFields()
{
    const QString previous = m_filterFieldCombo->currentText();
    m_filterFieldCombo->blockSignals(true);
    m_filterFieldCombo->clear();
    m_filterFieldCombo->addItem(QString::fromUtf8("全部字段"));
    for (const QString &header : currentHeaders()) {
        m_filterFieldCombo->addItem(header);
    }
    const int index = m_filterFieldCombo->findText(previous);
    m_filterFieldCombo->setCurrentIndex(index >= 0 ? index : 0);
    m_filterFieldCombo->blockSignals(false);
}

void QueryPage::updateStatus()
{
    m_statusLabel->setObjectName(QStringLiteral("MutedLabel"));
    const int visible = m_proxy->rowCount();
    const int total = m_model->rowCount();
    m_statusLabel->setText(QString::fromUtf8("当前显示 %1 条，共 %2 条记录").arg(visible).arg(total));
    m_statusLabel->style()->unpolish(m_statusLabel);
    m_statusLabel->style()->polish(m_statusLabel);
}
