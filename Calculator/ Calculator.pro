QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = EngineeringCalculator
TEMPLATE = app

SOURCES += \
    fractionwidget.cpp \
    main.cpp \
    mainwindow.cpp \
    calculator_engine.cpp

HEADERS += \
    fractionwidget.h \
    mainwindow.h \
    calculator_engine.h