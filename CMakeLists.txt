cmake_minimum_required(VERSION 3.10)
project(CALLMEKASATKA)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(GTEST_ROOT ${CMAKE_SOURCE_DIR}/sources/googletest)
set(GMOCK_ROOT ${CMAKE_SOURCE_DIR}/sources/googlemock)

add_library(gtest STATIC ${GTEST_ROOT}/src/gtest-all.cc)
target_include_directories(gtest PUBLIC ${GTEST_ROOT}/include)

add_library(gmock STATIC ${GMOCK_ROOT}/src/gmock-all.cc)
target_include_directories(gmock PUBLIC
    ${GMOCK_ROOT}/include
    ${GTEST_ROOT}/include
)
target_link_libraries(gmock gtest)

# ---------------------------------------------------------------------
# Основной исполняемый файл (включая все заголовки для отображения в IDE)
# ---------------------------------------------------------------------
add_executable(panzerknacker
    # Исходники
    main.cpp
    sources/DetectorFacade/chunkparser.cpp
    sources/DetectorFacade/datalogger.cpp
    sources/DetectorFacade/detectorparser.cpp
    sources/DetectorFacade/detectorworker.cpp
    sources/Helpers/crc8helper.cpp
    tests/test_chunkparser.cpp
    tests/test_crc8helper.cpp
    tests/test_datalogger.cpp
    tests/test_detectorparser.cpp
    tests/test_detectorworker.cpp

    # Заголовочные файлы
    sources/Data/Chunk.h
    sources/Data/DetectorData.h
    sources/Data/GlobalDataLength.h
    sources/DetectorFacade/chunkparser.h
    sources/DetectorFacade/datalogger.h
    sources/DetectorFacade/detectorparser.h
    sources/DetectorFacade/detectorworker.h
    sources/Helpers/crc8helper.h
    sources/Interfaces/IDataLogger.h
    sources/Interfaces/IDetectorWorker.h
    tests/mocks/MockDataLogger.h
    tests/mocks/MockDetectorWorker.h
)

# Пути для включений
target_include_directories(panzerknacker PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/tests
    ${GTEST_ROOT}/include
    ${GMOCK_ROOT}/include
)

# Группировка в IDE (Qt Creator / Visual Studio)
source_group("Sources" FILES main.cpp)
source_group("DetectorFacade" FILES
    sources/DetectorFacade/chunkparser.cpp
    sources/DetectorFacade/chunkparser.h
    sources/DetectorFacade/datalogger.cpp
    sources/DetectorFacade/datalogger.h
    sources/DetectorFacade/detectorparser.cpp
    sources/DetectorFacade/detectorparser.h
    sources/DetectorFacade/detectorworker.cpp
    sources/DetectorFacade/detectorworker.h
)
source_group("Data" FILES
    sources/Data/Chunk.h
    sources/Data/DetectorData.h
    sources/Data/GlobalDataLength.h
)
source_group("Helpers" FILES
    sources/Helpers/crc8helper.cpp
    sources/Helpers/crc8helper.h
)
source_group("Interfaces to tests" FILES
    sources/Interfaces/IDataLogger.h
    sources/Interfaces/IDetectorWorker.h
)
source_group("Tests" FILES
    tests/test_chunkparser.cpp
    tests/test_crc8helper.cpp
    tests/test_datalogger.cpp
    tests/test_detectorparser.cpp
    tests/test_detectorworker.cpp
)
source_group("Mocks" FILES
    tests/mocks/MockDataLogger.h
    tests/mocks/MockDetectorWorker.h
)

find_package(Threads REQUIRED)
target_link_libraries(panzerknacker
    gmock
    gtest
    Threads::Threads
)
