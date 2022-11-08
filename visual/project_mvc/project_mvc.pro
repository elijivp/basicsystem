#-------------------------------------------------
#
# Project created by QtCreator 2019-02-12T14:51:24
#
#-------------------------------------------------

QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

#INCLUDEPATH += ../basicsystem
INCLUDEPATH += ../../
INCLUDEPATH += ../../../bsdraw

TARGET = stateme
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
#DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11

DEFINES += BHBKEY_TYPE=QString
DEFINES += SOCK_QT
DEFINES += QT_USE
DEFINES += MAXCMDLEN=64
DEFINES += LOG_USEPRINTF
DEFINES += BSGLSLVER=130

QMAKE_CXXFLAGS += -Wno-old-style-cast
QMAKE_CXXFLAGS += -Wno-zero-as-null-pointer-constant

SOURCES += \
        main.cpp \
    bsqwidget.cpp \
    ../builder/bsqbuilder.cpp \
    ../../cmdhdl/BSqHalfCmdHandler.cpp \
    ../../slowtcp/BSPrec.cpp \
    ../../slowtcp/BSqHalfDataHandler.cpp \
    ../logger/BSqLogger.cpp \
    ../../../bsdraw/bsdrawgraph.cpp \
    ../../../bsdraw/core/bsqdraw.cpp \
    ../../../bsdraw/core/sheigen/bsshgenmain.cpp \
    somemaths.cpp

HEADERS += \
    bsqwidget.h \
    ../builder/bsqbuilder.h \
    ../../statemachine/BSStandardMachines.h \
    ../../ez/BSBufler.h \
    ../../cmdhdl/BSqHalfCmdHandler.h \
    ../../cmdhdl/BSICmdHandler.h \
    ../../slowtcp/BSPrec.h \
    ../../slowtcp/BSqHalfDataHandler.h \
    ../../waker/BSqWakers.h \
    ../../slowtcp/walkers/BSPrecPrinter.h \
    ../../slowtcp/walkers/BSqPrecPrinter.h \
    ../../slowtcp/walkers/BSPrecRecursive.h \
    ../../xchg/BSqTHandler.h \
    ../../statemachine/BSqMachine.h \
    ../logger/BSqLogger.h \
    ../../../bsdraw/bsdrawgraph.h \
    ../../../bsdraw/core/bsidrawcore.h \
    ../../../bsdraw/core/bsqdraw.h \
    ../../../bsdraw/core/bsdraw.h \
    ../../../bsdraw/core/sheigen/bsshgenmain.h \
    ../layout/bsqlayout.h \
    somemaths.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
