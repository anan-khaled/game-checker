QT += core gui widgets

CONFIG += c++17
TARGET = GameRequirementsChecker
TEMPLATE = app
VERSION = 1.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    hardwareinfo.cpp \
    gamerequirements.cpp \
    gameentry.cpp \
    gamedatabase.cpp \
    requirementchecker.cpp \
    gamecheckedemo.cpp

HEADERS += \
    mainwindow.h \
    hardwareinfo.h \
    gamerequirements.h \
    gameentry.h \
    gamedatabase.h \
    requirementchecker.h \
    gamecheckedemo.h

FORMS += \
    mainwindow.ui

# Platform-specific configuration
win32 {
    msvc {
        LIBS += -lwbemuuid -lole32 -loleaut32 -lws2_32
        QMAKE_CXXFLAGS += /EHsc /MP
    }
    mingw {
        QMAKE_CXXFLAGS += -fexceptions
    }
}

# Output directories
CONFIG(debug, debug|release) {
    DESTDIR = $$PWD/build/debug
    OBJECTS_DIR = $$DESTDIR/.obj
    MOC_DIR = $$DESTDIR/.moc
    RCC_DIR = $$DESTDIR/.rcc
    UI_DIR = $$DESTDIR/.ui
} else {
    DESTDIR = $$PWD/build/release
    OBJECTS_DIR = $$DESTDIR/.obj
    MOC_DIR = $$DESTDIR/.moc
    RCC_DIR = $$DESTDIR/.rcc
    UI_DIR = $$DESTDIR/.ui
}

