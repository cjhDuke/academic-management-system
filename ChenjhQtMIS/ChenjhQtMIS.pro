QT += widgets sql svg

CONFIG += c++17
CONFIG -= app_bundle

TEMPLATE = app
TARGET = ChenjhQtMIS

INCLUDEPATH += src

SOURCES += \
    src/AccountPage.cpp \
    src/AppIcons.cpp \
    src/AppSettings.cpp \
    src/AppStyle.cpp \
    src/AuthService.cpp \
    src/ConnectionDialog.cpp \
    src/CourseSelectionPage.cpp \
    src/DatabaseManager.cpp \
    src/FilterUtils.cpp \
    src/GradeEntryPage.cpp \
    src/GradeSubmissionPage.cpp \
    src/LoginDialog.cpp \
    src/MainWindow.cpp \
    src/QueryPage.cpp \
    src/Role.cpp \
    src/Security.cpp \
    src/SqlUtils.cpp \
    src/StudentProfilePage.cpp \
    src/TablePage.cpp \
    src/main.cpp

HEADERS += \
    src/AccountPage.h \
    src/AppIcons.h \
    src/AppSettings.h \
    src/AppStyle.h \
    src/AuthService.h \
    src/ConnectionDialog.h \
    src/CourseSelectionPage.h \
    src/DatabaseManager.h \
    src/FilterUtils.h \
    src/GradeEntryPage.h \
    src/GradeSubmissionPage.h \
    src/LoginDialog.h \
    src/MainWindow.h \
    src/QueryPage.h \
    src/Role.h \
    src/Security.h \
    src/SqlUtils.h \
    src/StudentProfilePage.h \
    src/TablePage.h

RESOURCES += resources/icons.qrc
