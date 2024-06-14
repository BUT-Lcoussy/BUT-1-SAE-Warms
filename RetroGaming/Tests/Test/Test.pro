QT += testlib
QT -= gui

CONFIG += qt console warn_on depend_includepath testcase
CONFIG -= app_bundle

TEMPLATE = app

INCLUDEPATH += $$PWD/../Warms/En-têtes

SOURCES += tst_test.cpp

HEADERS += ../Warms/En-têtes/player.h \
           ../Warms/En-têtes/terrain.h \
           ../Warms/En-têtes/water.h \
           ../Warms/En-têtes/powers.h
