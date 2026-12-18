QT += core gui network widgets

TARGET = ChatClient
TEMPLATE = app
CONFIG += c++11

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

HEADERS += \
    loginwidget.h \
    chatwidget.h

SOURCES += \
    main.cpp \
    loginwidget.cpp \
    chatwidget.cpp
