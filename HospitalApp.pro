QT += core gui sql widgets
CONFIG += c++17
TEMPLATE = app
TARGET = HospitalApp

SOURCES += \
    main.cpp \
    idatabase.cpp \
    masterview.cpp \
    loginview.cpp \
    welcomeview.cpp \
    doctorview.cpp \
    departmentview.cpp \
    patientview.cpp \
    patienteditview.cpp

HEADERS += \
    idatabase.h \
    masterview.h \
    loginview.h \
    welcomeview.h \
    doctorview.h \
    departmentview.h \
    patientview.h \
    patienteditview.h

FORMS += \
    masterview.ui \
    loginview.ui \
    welcomeview.ui \
    doctorview.ui \
    departmentview.ui \
    patientview.ui \
    patienteditview.ui
