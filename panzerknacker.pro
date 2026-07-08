QT -= gui

CONFIG += c++11 console
CONFIG -= app_bundle

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        DetectorFacade/chunkparser.cpp \
        DetectorFacade/datalogger.cpp \
        DetectorFacade/detectorparser.cpp \
        DetectorFacade/detectorworker.cpp \
        Helpers/crc8helper.cpp \
        main.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

HEADERS += \
    Data/Chunk.h \
    Data/DetectorData.h \
    DetectorFacade/chunkparser.h \
    DetectorFacade/datalogger.h \
    DetectorFacade/detectorparser.h \
    DetectorFacade/detectorworker.h \
    Helpers/crc8helper.h
