#include "AppStyle.h"

#include <QApplication>
#include <QColor>
#include <QFont>
#include <QPalette>
#include <QStyleFactory>

void AppStyle::apply(QApplication *app)
{
    app->setStyle(QStyleFactory::create(QStringLiteral("Fusion")));

    QFont font(QStringLiteral("Microsoft YaHei UI"));
    font.setPointSize(10);
    app->setFont(font);

    QPalette palette;
    palette.setColor(QPalette::Window, QColor(237, 240, 244));
    palette.setColor(QPalette::WindowText, QColor(32, 38, 51));
    palette.setColor(QPalette::Base, Qt::white);
    palette.setColor(QPalette::AlternateBase, QColor(248, 249, 251));
    palette.setColor(QPalette::Text, QColor(32, 38, 51));
    palette.setColor(QPalette::Button, Qt::white);
    palette.setColor(QPalette::ButtonText, QColor(32, 38, 51));
    palette.setColor(QPalette::Highlight, QColor(207, 78, 57));
    palette.setColor(QPalette::HighlightedText, Qt::white);
    app->setPalette(palette);

    app->setStyleSheet(QString::fromUtf8(R"QSS(
QWidget {
    color: #202633;
    background: #edf0f4;
    letter-spacing: 0px;
}
QLabel { background: transparent; }
QDialog { background: #edf0f4; }

QFrame#Rail {
    background: #242a35;
    border: none;
}
QLabel#RailBrand {
    color: #ffffff;
    background: #cf4e39;
    border-radius: 7px;
    font-size: 16px;
    font-weight: 800;
}
QToolButton#RailButton {
    width: 44px;
    height: 44px;
    padding: 0;
    border: none;
    border-radius: 6px;
    background: transparent;
}
QToolButton#RailButton:hover { background: #343b48; }
QToolButton#RailButton:checked { background: #cf4e39; }
QToolButton#RailUtilityButton {
    width: 44px;
    height: 44px;
    padding: 0;
    border: none;
    border-radius: 6px;
    background: transparent;
}
QToolButton#RailUtilityButton:hover { background: #343b48; }

QFrame#TopBar {
    background: #ffffff;
    border-bottom: 1px solid #d8dde5;
}
QLabel#ProductName {
    color: #202633;
    font-size: 15px;
    font-weight: 800;
}
QLabel#PageContext {
    color: #737d8e;
    font-size: 11px;
    font-weight: 600;
}
QLabel#UserAvatar {
    color: #2c5c91;
    background: #e4edf8;
    border-radius: 17px;
    font-weight: 800;
}

QFrame#Panel, QFrame#FilterPanel, QFrame#DialogSurface, QFrame#MetricCard, QGroupBox {
    background: #ffffff;
    border: 1px solid #d8dde5;
    border-radius: 7px;
}
QFrame#PanelHeader {
    background: #ffffff;
    border: none;
    border-bottom: 1px solid #d8dde5;
}
QFrame#FilterHeader {
    background: #ffffff;
    border: none;
    border-bottom: 1px solid #d8dde5;
}
QFrame#StatusStrip {
    background: #f7f8fa;
    border: none;
    border-top: 1px solid #e7eaf0;
}
QFrame#DialogHeader {
    background: #242a35;
    border: none;
}
QFrame#DialogAccent {
    background: #cf4e39;
    border-radius: 6px;
}

QLabel#PageTitle {
    color: #202633;
    font-size: 21px;
    font-weight: 800;
}
QLabel#PanelTitle {
    color: #202633;
    font-size: 14px;
    font-weight: 800;
}
QLabel#DialogTitle {
    color: #202633;
    font-size: 20px;
    font-weight: 800;
}
QFrame#DialogHeader QLabel#DialogTitle { color: #ffffff; }
QLabel#MutedLabel { color: #737d8e; }
QLabel#StatusGood { color: #197154; font-weight: 700; }
QLabel#StatusBad { color: #c23d48; font-weight: 700; }
QLabel#MetricValue { font-size: 21px; font-weight: 800; }
QLabel#MetricLabel { color: #737d8e; font-size: 11px; }

QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox {
    min-height: 36px;
    padding: 0 10px;
    color: #202633;
    background: #ffffff;
    border: 1px solid #d8dde5;
    border-radius: 5px;
    selection-background-color: #cf4e39;
}
QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus {
    border: 1px solid #cf4e39;
}
QLineEdit#CommandSearch {
    min-width: 300px;
    max-width: 430px;
    padding-left: 13px;
    background: #f7f8fa;
}
QComboBox::drop-down { width: 26px; border: none; }
QComboBox QAbstractItemView {
    color: #202633;
    background: #ffffff;
    border: 1px solid #d8dde5;
    selection-color: #202633;
    selection-background-color: #fbe9e5;
}

QPushButton, QToolButton#ToolbarButton {
    min-height: 36px;
    padding: 0 12px;
    color: #4f5969;
    background: #ffffff;
    border: 1px solid #d8dde5;
    border-radius: 5px;
    font-weight: 700;
}
QPushButton:hover, QToolButton#ToolbarButton:hover {
    color: #cf4e39;
    border-color: #cf4e39;
    background: #fff9f7;
}
QPushButton#PrimaryButton {
    color: #ffffff;
    background: #cf4e39;
    border-color: #cf4e39;
}
QPushButton#PrimaryButton:hover { background: #b94230; border-color: #b94230; }
QPushButton#DangerButton {
    color: #ffffff;
    background: #c23d48;
    border-color: #c23d48;
}
QPushButton#DangerButton:hover { background: #a8323c; border-color: #a8323c; }
QPushButton#GhostButton { background: #ffffff; }
QPushButton#AccentButton {
    color: #ffffff;
    background: #2c5c91;
    border-color: #2c5c91;
}
QPushButton#AccentButton:hover { background: #234c79; border-color: #234c79; }
QToolButton#IconButton {
    width: 36px;
    height: 36px;
    padding: 0;
    color: #4f5969;
    background: #ffffff;
    border: 1px solid #d8dde5;
    border-radius: 5px;
}
QToolButton#IconButton:hover { border-color: #cf4e39; background: #fff9f7; }

QTableView {
    color: #202633;
    background: #ffffff;
    alternate-background-color: #fafbfc;
    border: none;
    gridline-color: #e7eaf0;
    selection-color: #202633;
    selection-background-color: #fbe9e5;
}
QTableView::item { padding: 5px 9px; border-bottom: 1px solid #eef0f3; }
QTableView::item:hover { background: #fff7f5; }
QHeaderView { background: #f5f6f8; }
QHeaderView::section {
    min-height: 38px;
    padding: 0 10px;
    color: #737d8e;
    background: #f5f6f8;
    border: none;
    border-right: 1px solid #e5e8ed;
    border-bottom: 1px solid #d8dde5;
    font-size: 12px;
    font-weight: 800;
}
QTableCornerButton::section {
    background: #f5f6f8;
    border: none;
    border-bottom: 1px solid #d8dde5;
}

QTabWidget::pane { background: #ffffff; border: 1px solid #d8dde5; border-radius: 5px; }
QTabBar::tab {
    min-height: 34px;
    padding: 0 14px;
    color: #737d8e;
    background: #f5f6f8;
    border: 1px solid #d8dde5;
    border-bottom: none;
}
QTabBar::tab:first { border-top-left-radius: 5px; }
QTabBar::tab:selected { color: #cf4e39; background: #ffffff; border-top: 2px solid #cf4e39; }

QGroupBox { margin-top: 12px; padding: 14px 10px 10px; }
QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; font-weight: 700; }
QCheckBox { spacing: 8px; background: transparent; }
QSplitter::handle { background: #dfe3e9; width: 1px; }
QMenu { color: #202633; background: #ffffff; border: 1px solid #d8dde5; padding: 5px; }
QMenu::item { min-height: 30px; padding: 0 24px 0 10px; border-radius: 4px; }
QMenu::item:selected { color: #cf4e39; background: #fbe9e5; }
QStatusBar { background: #ffffff; border-top: 1px solid #d8dde5; }
QToolTip { color: #ffffff; background: #242a35; border: none; padding: 6px; }

QScrollBar:vertical { width: 11px; background: #eef0f3; margin: 0; }
QScrollBar::handle:vertical { min-height: 32px; background: #adb5c1; border-radius: 5px; }
QScrollBar:horizontal { height: 11px; background: #eef0f3; margin: 0; }
QScrollBar::handle:horizontal { min-width: 32px; background: #adb5c1; border-radius: 5px; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
)QSS"));
}
