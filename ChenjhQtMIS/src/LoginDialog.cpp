#include "LoginDialog.h"

#include "AppIcons.h"
#include "ConnectionDialog.h"
#include "DatabaseManager.h"
#include "Security.h"

#include <QFrame>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QToolButton>
#include <QVBoxLayout>

LoginDialog::LoginDialog(AuthService *authService, QWidget *parent)
    : QDialog(parent)
    , m_authService(authService)
{
    setWindowTitle(QString::fromUtf8("教务管理系统登录"));
    resize(640, 460);
    setMinimumSize(600, 430);

    m_usernameEdit = new QLineEdit(Security::defaultAdminUsername(), this);
    m_usernameEdit->setPlaceholderText(QString::fromUtf8("请输入账号"));
    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setPlaceholderText(QString::fromUtf8("请输入密码"));
    m_statusLabel = new QLabel(this);
    m_statusLabel->setObjectName(QStringLiteral("MutedLabel"));
    m_statusLabel->setWordWrap(true);

    auto *passwordContainer = new QWidget(this);
    auto *passwordLayout = new QHBoxLayout(passwordContainer);
    passwordLayout->setContentsMargins(0, 0, 0, 0);
    passwordLayout->setSpacing(7);
    auto *visibilityButton = new QToolButton(passwordContainer);
    visibilityButton->setObjectName(QStringLiteral("IconButton"));
    AppIcons::apply(visibilityButton, QStringLiteral("eye"), QString::fromUtf8("显示或隐藏密码"));
    passwordLayout->addWidget(m_passwordEdit, 1);
    passwordLayout->addWidget(visibilityButton);

    auto *form = new QFormLayout;
    form->setHorizontalSpacing(14);
    form->setVerticalSpacing(12);
    form->addRow(QString::fromUtf8("登录账号"), m_usernameEdit);
    form->addRow(QString::fromUtf8("登录密码"), passwordContainer);

    auto *loginButton = new QPushButton(QString::fromUtf8("登录系统"), this);
    loginButton->setObjectName(QStringLiteral("PrimaryButton"));
    AppIcons::apply(loginButton, QStringLiteral("log-out"), QString(), Qt::white);
    auto *databaseButton = new QPushButton(QString::fromUtf8("数据库设置"), this);
    AppIcons::apply(databaseButton, QStringLiteral("database"));
    auto *initButton = new QPushButton(QString::fromUtf8("修复账号表"), this);
    AppIcons::apply(initButton, QStringLiteral("shield"));
    auto *exitButton = new QPushButton(QString::fromUtf8("退出"), this);

    auto *header = new QFrame(this);
    header->setObjectName(QStringLiteral("DialogHeader"));
    auto *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(24, 16, 24, 16);
    auto *accent = new QLabel(QString::fromUtf8("教"), header);
    accent->setObjectName(QStringLiteral("DialogAccent"));
    accent->setAlignment(Qt::AlignCenter);
    accent->setFixedSize(38, 38);
    accent->setStyleSheet(QStringLiteral("color: white; font-size: 16px; font-weight: 800;"));
    auto *headerText = new QVBoxLayout;
    auto *title = new QLabel(QString::fromUtf8("高校教务管理系统"), header);
    title->setObjectName(QStringLiteral("DialogTitle"));
    auto *subtitle = new QLabel(QStringLiteral("CHENJH ACADEMIC CONSOLE"), header);
    subtitle->setStyleSheet(QStringLiteral("color: #aeb6c5; background: transparent; font-size: 10px;"));
    headerText->addWidget(title);
    headerText->addWidget(subtitle);
    headerLayout->addWidget(accent);
    headerLayout->addLayout(headerText);
    headerLayout->addStretch();

    auto *surface = new QFrame(this);
    surface->setObjectName(QStringLiteral("DialogSurface"));
    auto *surfaceLayout = new QVBoxLayout(surface);
    surfaceLayout->setContentsMargins(34, 26, 34, 26);
    surfaceLayout->setSpacing(14);
    auto *welcome = new QLabel(QString::fromUtf8("登录教务控制台"), surface);
    welcome->setObjectName(QStringLiteral("DialogTitle"));
    auto *tip = new QLabel(QString::fromUtf8("学生、教师和管理员使用统一入口，系统会根据账号加载对应权限。"), surface);
    tip->setObjectName(QStringLiteral("MutedLabel"));
    tip->setWordWrap(true);
    auto *secondaryButtons = new QHBoxLayout;
    secondaryButtons->addWidget(databaseButton);
    secondaryButtons->addWidget(initButton);
    secondaryButtons->addStretch();
    secondaryButtons->addWidget(exitButton);
    surfaceLayout->addWidget(welcome);
    surfaceLayout->addWidget(tip);
    surfaceLayout->addLayout(form);
    surfaceLayout->addWidget(m_statusLabel);
    surfaceLayout->addWidget(loginButton);
    surfaceLayout->addLayout(secondaryButtons);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 22, 24, 22);
    layout->setSpacing(0);
    layout->addWidget(header);
    layout->addWidget(surface, 1);

    connect(loginButton, &QPushButton::clicked, this, &LoginDialog::login);
    connect(initButton, &QPushButton::clicked, this, &LoginDialog::initializeAccounts);
    connect(databaseButton, &QPushButton::clicked, this, &LoginDialog::openDatabaseSettings);
    connect(visibilityButton, &QToolButton::clicked, this, &LoginDialog::togglePasswordVisibility);
    connect(exitButton, &QPushButton::clicked, this, &LoginDialog::reject);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginDialog::login);
    ensureAccounts();
}

CurrentUser LoginDialog::currentUser() const
{
    return m_user;
}

bool LoginDialog::ensureAccounts()
{
    if (m_accountsReady) {
        return true;
    }
    QString error;
    if (!m_authService->ensureAccountTable(&error)) {
        m_statusLabel->setObjectName(QStringLiteral("StatusBad"));
        m_statusLabel->setText(QString::fromUtf8("账号表未初始化：%1").arg(error));
        return false;
    }
    m_accountsReady = true;
    m_statusLabel->setObjectName(QStringLiteral("StatusGood"));
    m_statusLabel->setText(QString::fromUtf8("● 数据库连接正常 · %1").arg(DatabaseManager::instance().connectionSummary()));
    return true;
}

void LoginDialog::initializeAccounts()
{
    m_accountsReady = false;
    if (ensureAccounts()) {
        QMessageBox::information(this, QString::fromUtf8("账号表就绪"), QString::fromUtf8("账号表已创建或修复，缺失的默认账号已补齐。"));
    } else {
        QMessageBox::critical(this, QString::fromUtf8("初始化失败"), m_statusLabel->text());
    }
}

void LoginDialog::openDatabaseSettings()
{
    ConnectionDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        m_accountsReady = false;
        ensureAccounts();
    }
}

void LoginDialog::togglePasswordVisibility()
{
    m_passwordEdit->setEchoMode(m_passwordEdit->echoMode() == QLineEdit::Password ? QLineEdit::Normal : QLineEdit::Password);
}

void LoginDialog::login()
{
    if (!ensureAccounts()) {
        QMessageBox::critical(this, QString::fromUtf8("无法登录"), m_statusLabel->text());
        return;
    }
    QString error;
    CurrentUser user;
    if (!m_authService->login(m_usernameEdit->text(), m_passwordEdit->text(), &user, &error)) {
        QMessageBox::warning(this, QString::fromUtf8("登录失败"), error);
        return;
    }
    m_user = user;
    accept();
}
