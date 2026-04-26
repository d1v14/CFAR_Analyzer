BUILD_PATH = $$PWD/../build
DESTDIR = $$BUILD_PATH/bin

defineTest(addDirToBuild) {
    dir_name = $$1
    full_dir_name = $$BUILD_PATH/$$dir_name/
    c_macro_name = $$2

    clean_name = $$replace(dir_name, [/\\\\], _)
    temp_name = install_$$clean_name

    eval($${temp_name}.path = $$full_dir_name)
    eval($${temp_name}.files = $$PWD/$$dir_name/*)

    export($${temp_name}.path)
    export($${temp_name}.files)
    INSTALLS += $$temp_name
    export(INSTALLS)

    DEFINES += $${c_macro_name}=\\\"$$full_dir_name\\\"
    export(DEFINES)

    return(true)
}

QT       += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
CONFIG += c++17

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    CustomWidgets/customdockwidget.cpp \
    CustomWidgets/custommainwindow.cpp \
    CustomWidgets/filegeneratewidget.cpp \
    CustomWidgets/filepreviewwidget.cpp \
    CustomWidgets/filetablepresentation.cpp \
    CustomWidgets/mainwindow.cpp \
    CustomWidgets/tableparameters.cpp \
    CustomWidgets/tablewidget.cpp \
    CustomWidgets/windowparams.cpp \
    Thread/backgroundthread.cpp \
    Thread/threadworker.cpp \
    main.cpp

HEADERS += \
    CustomWidgets/customdockwidget.h \
    CustomWidgets/custommainwindow.h \
    CustomWidgets/filegeneratewidget.h \
    CustomWidgets/filepreviewwidget.h \
    CustomWidgets/filetablepresentation.h \
    CustomWidgets/mainwindow.h \
    CustomWidgets/tableparameters.h \
    CustomWidgets/tablewidget.h \
    CustomWidgets/windowparams.h \
    Events/CreateTablePresentationEvent.h \
    Events/ReadDataFromFileEvent.h \
    Events/calcuatecfarevent.h \
    Events/calculatevaluesinfileevent.h \
    Events/customeventtypes.h \
    Thread/backgroundthread.h \
    Thread/threadworker.h


addDirToBuild(styles, STYLES_PATH)
addDirToBuild(input_data, INPUT_DATA_PATH)
addDirToBuild(icons, ICONS_PATH)

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/binэ
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    icons/close.svg \
    icons/float.svg \
    styles/dockwidget_stylesheet.json \
    styles/label_stylesheet.json \
    styles/main_stylesheet.json \
    styles/main_stylesheet.qss

win32 {
    WINDEPLOYQT = $$[QT_INSTALL_BINS]/windeployqt.exe
    QMAKE_POST_LINK += $$shell_quote($$WINDEPLOYQT) --compiler-runtime $$shell_quote($$DESTDIR/$${TARGET}.exe)
}
