QT += core gui network widgets

TARGET = ChatServer
TEMPLATE = app
CONFIG += c++11

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

HEADERS += \
    serverwindow.h \
    clienthandler.h

SOURCES += \
    main.cpp \
    serverwindow.cpp \
    clienthandler.cpp
