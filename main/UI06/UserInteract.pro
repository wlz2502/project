QT += core gui widgets
TARGET = UserInteract
TEMPLATE = app
CONFIG += c++11
DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += main.cpp mainwindow.cpp camera01.cpp car_control.cpp
HEADERS+= mainwindow.h camera01.h car_control.h
FORMS += mainwindow.ui

INCLUDEPATH += /usr/include/opencv4
LIBS += -L/usr/lib/aarch64-linux-gnu \
        -lopencv_core \
        -lopencv_imgproc \
        -lopencv_imgcodecs \
        -lopencv_videoio

target.path = /userdata
INSTALLS += target
