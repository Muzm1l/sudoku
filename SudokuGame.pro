QT += core widgets

CONFIG += c++17

TARGET = SudokuGame
TEMPLATE = app

# The following define makes your compiler warn you if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    MainWindow.cpp \
    SudokuModel.cpp \
    SudokuGridWidget.cpp

HEADERS += \
    MainWindow.h \
    SudokuModel.h \
    SudokuGridWidget.h

# Optional: Enable okiidoku library support
# Uncomment the following if you have okiidoku installed:
# DEFINES += USE_OKIIDOKU
# INCLUDEPATH += /path/to/okiidoku/include
# LIBS += -L/path/to/okiidoku/lib -lokiidoku

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

