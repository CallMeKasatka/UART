QT -= gui

CONFIG += c++17 console
CONFIG -= app_bundle


INCLUDEPATH += $$PWD/googletest/include
INCLUDEPATH += $$PWD/googlemock/include


SOURCES += \
    DetectorFacade/chunkparser.cpp \
    DetectorFacade/datalogger.cpp \
    DetectorFacade/detectorparser.cpp \
    DetectorFacade/detectorworker.cpp \
    Helpers/crc8helper.cpp


SOURCES += main.cpp

# Заголовки вашего проекта
HEADERS += \
    Data/Chunk.h \
    Data/DetectorData.h \
    DetectorFacade/chunkparser.h \
    DetectorFacade/datalogger.h \
    DetectorFacade/detectorparser.h \
    DetectorFacade/detectorworker.h \
    Helpers/crc8helper.h

# Правила развертывания
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# Для Google Mock и Google Test требуется pthread
LIBS += -lpthread
