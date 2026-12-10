QT += core gui network widgets
CONFIG += c++17 console
TARGET = ChatServer
TEMPLATE = app

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    main.cpp \
    chatserver.cpp \
    serverworker.cpp \
    mainwindow.cpp

HEADERS += \
    chatserver.h \
    serverworker.h \
    mainwindow.h

FORMS += \
    mainwindow.ui
