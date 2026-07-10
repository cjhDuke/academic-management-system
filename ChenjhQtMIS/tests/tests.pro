QT += testlib core sql
CONFIG += testcase c++17 console
CONFIG -= app_bundle

TEMPLATE = app
TARGET = tst_core

INCLUDEPATH += ../src

SOURCES += \
    tst_core.cpp \
    ../src/Security.cpp \
    ../src/Role.cpp \
    ../src/DatabaseManager.cpp \
    ../src/FilterUtils.cpp \
    ../src/SqlUtils.cpp

HEADERS += \
    ../src/Security.h \
    ../src/Role.h \
    ../src/DatabaseManager.h \
    ../src/FilterUtils.h \
    ../src/SqlUtils.h
