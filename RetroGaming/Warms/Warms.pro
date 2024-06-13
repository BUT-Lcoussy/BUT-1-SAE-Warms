QT       += core gui gamepad

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    counter.cpp \
    game.cpp \
    gamewidget.cpp \
    gamepadhandler.cpp \
    grapplinghook.cpp \
    main.cpp \
    gui.cpp \
    menu.cpp \
    pickaxe.cpp \
    player.cpp \
    powers.cpp \
    revolver.cpp \
    rifle.cpp \
    rocket.cpp \
    salon.cpp \
    terrain.cpp \
    ui.cpp \
    water.cpp \
    weapon.cpp

HEADERS += \
    counter.h \
    game.h \
    gamewidget.h \
    gamepadhandler.h \
    grapplinghook.h \
    gui.h \
    menu.h \
    pickaxe.h \
    player.h \
    powers.h \
    revolver.h \
    rifle.h \
    rocket.h \
    salon.h \
    terrain.h \
    ui.h \
    water.h \
    weapon.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    Ressource.qrc

DISTFILES += \
    ../.gitignore \
    hjvvjh
