QT       += core gui widgets multimedia network

CONFIG   += c++11

SOURCES += \
    Defense.cpp \
    enemy.cpp \
    gamemap.cpp \
    gameview.cpp \
    main.cpp \
    mainwindow.cpp \
    projectile.cpp \
    wave.cpp \
    gamestate.cpp \
    networkmanager.cpp \
    serverbrowserdialog.cpp

HEADERS  += \
    Defense.h \
    enemy.h \
    gamemap.h \
    gameview.h \
    mainwindow.h \
    projectile.h \
    wave.h \
    gamestate.h \
    networkmanager.h \
    serverbrowserdialog.h

RESOURCES += \
    towerdefense.qrc
