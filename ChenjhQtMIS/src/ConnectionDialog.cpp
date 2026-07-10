#include "ConnectionDialog.h"

#include "AppIcons.h"
#include "AppSettings.h"
#include "DatabaseManager.h"

#include <QCheckBox>
#include <QFormLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

ConnectionDialog::ConnectionDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QString::fromUtf8("数据库连接设置"));
    resize(680, 560);
    setMinimumSize(640, 520);

    const DbConfig defaults = AppSettings::databaseConfig();
    m_hostEdit = new QLineEdit(defaults.host, this);
    m_portSpin = new QSpinBox(this);
    m_portSpin->setRange(1, 65535);
    m_portSpin->setValue(defaults.port);
    m_databaseEdit = new QLineEdit(defaults.databaseName, this);
    m_usernameEdit = new QLineEdit(defaults.username, this);
    m_passwordEdit = new QLineEdit(defaults.password, this);
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_schemaEdit = new QLineEdit(defaults.schema, this);
    m_rememberCheck = new QCheckBox(QString::fromUtf8("记住本次数据库配置"), this);
    m_rememberCheck->setChecked(true);
    m_driverLabel = new QLabel(QString::fromUtf8("可用 Qt SQL 驱动：%1")
                                  .arg(DatabaseManager::instance().availableDrivers().join(QStringLiteral(", "))), this);
    m_driverLabel->setObjectName(QStringLiteral("MutedLabel"));
    m_driverLabel->setWordWrap(true);

    auto *form = new QFormLayout;
    form->setHorizontalSpacing(14);
    form->setVerticalSpacing(10);
    form->addRow(QString::fromUtf8("主机地址"), m_hostEdit);
    form->addRow(QString::fromUtf8("端口"), m_portSpin);
    form->addRow(QString::fromUtf8("数据库"), m_databaseEdit);
    form->addRow(QString::fromUtf8("用户名"), m_usernameEdit);
    form->addRow(QString::fromUtf8("密码"), m_passwordEdit);
    form->addRow(QString::fromUtf8("Schema"), m_schemaEdit);
    form->addRow(QString(), m_rememberCheck);

    auto *connectButton = new QPushButton(QString::fromUtf8("测试并连接"), this);
    connectButton->setObjectName(QStringLiteral("PrimaryButton"));
    AppIcons::apply(connectButton, QStringLiteral("database"), QString(), Qt::white);
    auto *cancelButton = new QPushButton(QString::fromUtf8("取消"), this);
    auto *buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(connectButton);

    auto *header = new QFrame(this);
    header->setObjectName(QStringLiteral("DialogHeader"));
    auto *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(24, 16, 24, 16);
    auto *accent = new QLabel(QStringLiteral("DB"), header);
    accent->setObjectName(QStringLiteral("DialogAccent"));
    accent->setAlignment(Qt::AlignCenter);
    accent->setFixedSize(42, 38);
    accent->setStyleSheet(QStringLiteral("color: white; font-size: 13px; font-weight: 800;"));
    auto *headerText = new QVBoxLayout;
    auto *title = new QLabel(QString::fromUtf8("数据库连接设置"), header);
    title->setObjectName(QStringLiteral("DialogTitle"));
    auto *subtitle = new QLabel(QStringLiteral("OPENGAUSS CONNECTION"), header);
    subtitle->setStyleSheet(QStringLiteral("color: #aeb6c5; background: transparent; font-size: 10px;"));
    headerText->addWidget(title);
    headerText->addWidget(subtitle);
    headerLayout->addWidget(accent);
    headerLayout->addLayout(headerText);
    headerLayout->addStretch();

    auto *surface = new QFrame(this);
    surface->setObjectName(QStringLiteral("DialogSurface"));
    auto *surfaceLayout = new QVBoxLayout(surface);
    surfaceLayout->setContentsMargins(32, 24, 32, 26);
    surfaceLayout->setSpacing(14);
    auto *tip = new QLabel(QString::fromUtf8("程序启动时会优先自动连接。只有自动连接失败或手动修改配置时才需要使用此页面。"), surface);
    tip->setObjectName(QStringLiteral("MutedLabel"));
    tip->setWordWrap(true);
    surfaceLayout->addWidget(tip);
    surfaceLayout->addLayout(form);
    surfaceLayout->addWidget(m_driverLabel);
    surfaceLayout->addStretch();
    surfaceLayout->addLayout(buttonLayout);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 22, 24, 22);
    layout->setSpacing(0);
    layout->addWidget(header);
    layout->addWidget(surface, 1);
    connect(connectButton, &QPushButton::clicked, this, &ConnectionDialog::tryConnect);
    connect(cancelButton, &QPushButton::clicked, this, &ConnectionDialog::reject);
}

DbConfig ConnectionDialog::config() const
{
    DbConfig cfg;
    cfg.host = m_hostEdit->text().trimmed();
    cfg.port = m_portSpin->value();
    cfg.databaseName = m_databaseEdit->text().trimmed();
    cfg.username = m_usernameEdit->text().trimmed();
    cfg.password = m_passwordEdit->text();
    cfg.schema = m_schemaEdit->text().trimmed();
    return cfg;
}

void ConnectionDialog::tryConnect()
{
    QString error;
    if (!DatabaseManager::instance().open(config(), &error)) {
        QMessageBox::critical(this, QString::fromUtf8("连接失败"), error);
        return;
    }
    QString queryError;
    if (!DatabaseManager::instance().runSimpleQuery(QStringLiteral("SELECT current_database(), current_user, current_schema()"), &queryError)) {
        QMessageBox::critical(this, QString::fromUtf8("连接验证失败"), queryError);
        return;
    }
    if (m_rememberCheck->isChecked()) {
        AppSettings::saveDatabaseConfig(config());
    }
    accept();
}
