QT += core gui network widgets
CONFIG += c++17 console
TARGET = ChatClient
TEMPLATE = app

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    main.cpp \
    chatclient.cpp \
    mainwindow.cpp

HEADERS += \
    chatclient.h \
    mainwindow.h

FORMS += \
    mainwindow.ui
