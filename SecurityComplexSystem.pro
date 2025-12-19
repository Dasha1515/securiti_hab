QT += gui network sql widgets

CONFIG += c++17 console
TARGET = run

# Пути включения
INCLUDEPATH += core database gui webserver

# PostgreSQL
unix: LIBS += -lpq
win32: LIBS += -llibpq

unix: INCLUDEPATH += /usr/include/postgresql
win32: INCLUDEPATH += "C:/Program Files/PostgreSQL/*/include"

# Файлы проекта
FORMS += gui/mainwindow.ui

HEADERS += \
    gui/mainwindow.h \
    webserver/webserver.h \
    database/database_manager.h \
    core/constants.h \
    core/config.h \
    core/auth.h \

# Источники
SOURCES += \
    gui/main_qt.cpp \
    gui/mainwindow_core.cpp \
    gui/mainwindow_ui.cpp \
    gui/mainwindow_menubar.cpp \
    gui/mainwindow_connections.cpp \
    gui/mainwindow_webserver.cpp \
    gui/mainwindow_operations.cpp \
    gui/mainwindow_helpers.cpp \
    webserver/webserver_core.cpp \
    webserver/webserver_handlers.cpp \
    webserver/webserver_content_generate.cpp \
    webserver/webserver_content_tables.cpp \
    webserver/webserver_content_search.cpp \
    webserver/webserver_content_auth.cpp \
    webserver/webserver_content_parsing.cpp \
    database/database_manager.cpp \


# Для отладки
CONFIG(debug, debug|release) {
    QMAKE_CXXFLAGS += -g -O0 -Wall -Wextra
    DEFINES += DEBUG=1
    TARGET = SecurityComplexSystem_debug
} else {
    QMAKE_CXXFLAGS += -O2 -Wall
    DEFINES += NDEBUG=1
}

win32 {
    RC_ICONS = icon.ico
    QMAKE_LFLAGS += -static-libgcc -static-libstdc++
}

unix {
    QMAKE_CXXFLAGS += -std=c++17
    # Для работы с сокетами в Unix
    LIBS += -lpthread
}

# Дополнительные предупреждения
QMAKE_CXXFLAGS += -Wno-unused-parameter

# Генерация MOC-файлов для всех заголовков Qt
QT += core gui network

CONFIG += object_parallel_to_source


QT -= xml


# Дополнительные параметры линковки
win32: LIBS += -lws2_32
