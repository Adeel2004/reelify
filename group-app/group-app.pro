
QT += core gui widgets multimedia multimediawidgets qml quick

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    campage.cpp \
    filemanager.cpp \
    homepage.cpp \
    login.cpp \
    main.cpp \
    main_window.cpp \
    menubar.cpp \
    personal_feed.cpp \
    settingspage.cpp \
    titlebar.cpp

HEADERS += \
    campage.h \
    filemanager.h \
    homepage.h \
    login.h \
    main_window.h \
    menubar.h \
    personal_feed.h \
    settingspage.h \
    titlebar.h

FORMS += \
    main_window.ui

TRANSLATIONS += group-app_fr.ts \
                group-app_de.ts

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    translations.qrc \
    icons.qrc
