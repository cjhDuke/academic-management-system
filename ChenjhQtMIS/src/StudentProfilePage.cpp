#include "StudentProfilePage.h"

#include "AppIcons.h"
#include "DatabaseManager.h"
#include "SqlUtils.h"

#include <QFormLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QSqlError>
#include <QSqlQuery>
#include <QVBoxLayout>

StudentProfilePage::StudentProfilePage(const QString &studentNo, QWidget *parent)
    : QWidget(parent)
    , m_studentNo(studentNo)
    , m_studentNoValue(new QLabel(this))
    , m_nameValue(new QLabel(this))
    , m_classValue(new QLabel(this))
    , m_creditsValue(new QLabel(this))
    , m_phoneEdit(new QLineEdit(this))
    , m_addressEdit(new QLineEdit(this))
    , m_statusLabel(new QLabel(this))
{
    auto *panel = new QFrame(this);
    panel->setObjectName(QStringLiteral("Panel"));
    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(24, 20, 24, 22);
    layout->setSpacing(16);

    auto *title = new QLabel(QString::fromUtf8("个人资料"), panel);
    title->setObjectName(QStringLiteral("PageTitle"));
    auto *tip = new QLabel(QString::fromUtf8("学号、姓名、班级和学分由教务信息维护；你只能修改联系电话和联系地址。"), panel);
    tip->setObjectName(QStringLiteral("MutedLabel"));
    tip->setWordWrap(true);
    layout->addWidget(title);
    layout->addWidget(tip);

    auto *form = new QFormLayout;
    form->setHorizontalSpacing(24);
    form->setVerticalSpacing(14);
    form->addRow(QString::fromUtf8("学号"), m_studentNoValue);
    form->addRow(QString::fromUtf8("姓名"), m_nameValue);
    form->addRow(QString::fromUtf8("班级"), m_classValue);
    form->addRow(QString::fromUtf8("已修学分"), m_creditsValue);
    form->addRow(QString::fromUtf8("联系电话"), m_phoneEdit);
    form->addRow(QString::fromUtf8("联系地址"), m_addressEdit);
    m_phoneEdit->setMaxLength(30);
    m_phoneEdit->setPlaceholderText(QString::fromUtf8("数字、空格、+ 或 -"));
    m_phoneEdit->setValidator(new QRegularExpressionValidator(QRegularExpression(QStringLiteral("[0-9+\\- ]*")), m_phoneEdit));
    m_addressEdit->setMaxLength(200);
    m_addressEdit->setPlaceholderText(QString::fromUtf8("最多 200 个字符"));
    layout->addLayout(form);

    auto *actions = new QHBoxLayout;
    actions->addStretch();
    auto *refreshButton = new QPushButton(QString::fromUtf8("刷新"), panel);
    auto *saveButton = new QPushButton(QString::fromUtf8("保存联系方式"), panel);
    saveButton->setObjectName(QStringLiteral("PrimaryButton"));
    AppIcons::apply(refreshButton, QStringLiteral("refresh"));
    AppIcons::apply(saveButton, QStringLiteral("save"), QString(), Qt::white);
    actions->addWidget(refreshButton);
    actions->addWidget(saveButton);
    layout->addLayout(actions);

    m_statusLabel->setObjectName(QStringLiteral("MutedLabel"));
    m_statusLabel->setWordWrap(true);
    layout->addWidget(m_statusLabel);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(22, 20, 22, 22);
    root->addWidget(panel);
    root->addStretch();

    connect(refreshButton, &QPushButton::clicked, this, &StudentProfilePage::refresh);
    connect(saveButton, &QPushButton::clicked, this, &StudentProfilePage::saveContact);
    refresh();
}

void StudentProfilePage::refresh()
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QString::fromUtf8(R"SQL(
SELECT s."cjh_Sno11", s."cjh_Sname11", c."cjh_ClassName11", s."cjh_TotalCredits11",
       COALESCE(s."cjh_Phone11", ''), COALESCE(s."cjh_Address11", '')
FROM %1 s JOIN %2 c ON c."cjh_ClassNo11" = s."cjh_ClassNo11"
WHERE s."cjh_Sno11" = ?
)SQL").arg(DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Students11")),
           DatabaseManager::instance().qualifiedName(QStringLiteral("Chenjh_Classes11"))));
    query.addBindValue(m_studentNo);
    if (!query.exec() || !query.next()) {
        m_statusLabel->setText(QString::fromUtf8("个人资料加载失败：%1").arg(query.lastError().text()));
        return;
    }
    m_studentNoValue->setText(query.value(0).toString());
    m_nameValue->setText(query.value(1).toString());
    m_classValue->setText(query.value(2).toString());
    m_creditsValue->setText(query.value(3).toString());
    m_phoneEdit->setText(query.value(4).toString());
    m_addressEdit->setText(query.value(5).toString());
    m_statusLabel->setText(QString::fromUtf8("资料已刷新。"));
}

void StudentProfilePage::saveContact()
{
    const QString sql = SqlUtils::procedureCall(
        DatabaseManager::instance().qualifiedName(QStringLiteral("proc_Chenjh_UpdateStudentContact11")),
        {SqlUtils::quotedLiteral(m_studentNo), SqlUtils::quotedLiteral(m_phoneEdit->text().trimmed()),
         SqlUtils::quotedLiteral(m_addressEdit->text().trimmed())});
    QSqlQuery query(DatabaseManager::instance().database());
    if (!query.exec(sql)) {
        QMessageBox::critical(this, QString::fromUtf8("保存失败"), query.lastError().text());
        return;
    }
    refresh();
    QMessageBox::information(this, QString::fromUtf8("保存完成"), QString::fromUtf8("联系电话和联系地址已更新。"));
}

