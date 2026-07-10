cmake_minimum_required(VERSION 3.10)
project(TOMYAM)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Исполняемый файл
add_executable(TOMYAM
    main.cpp
    sources/DetectorFacade/chunkparser.cpp
    sources/DetectorFacade/datalogger.cpp
    sources/DetectorFacade/detectorparser.cpp
    sources/DetectorFacade/detectorworker.cpp
    sources/Helpers/crc8helper.cpp
    sources/Data/GlobalDataLength.h
)

# Заголовочные файлы (для отображения в IDE – необязательно)
target_sources(TOMYAM PRIVATE
    sources/Data/Chunk.h
    sources/Data/DetectorData.h
    sources/DetectorFacade/chunkparser.h
    sources/DetectorFacade/datalogger.h
    sources/DetectorFacade/detectorparser.h
    sources/DetectorFacade/detectorworker.h
    sources/Helpers/crc8helper.h
    sources/Interfaces/IDataLogger.h    
    sources/Interfaces/IDetectorWorker.h
)

# Добавляем корневую директорию в путь поиска заголовков
# (чтобы #include "Data/Chunk.h" и т.п. работали)
target_include_directories(TOMYAM PRIVATE
    ${CMAKE_SOURCE_DIR}
)

# (Опционально) флаги компиляции
# target_compile_options(TOMYAM PRIVATE -Wall -Wextra -Wpedantic)

# (Опционально) группировка в IDE
source_group("Sources" FILES main.cpp)
source_group("DetectorFacade" FILES
    sources/DetectorFacade/chunkparser.cpp sources/DetectorFacade/chunkparser.h
    sources/DetectorFacade/datalogger.cpp sources/DetectorFacade/datalogger.h
    sources/DetectorFacade/detectorparser.cpp sources/DetectorFacade/detectorparser.h
    sources/DetectorFacade/detectorworker.cpp sources/DetectorFacade/detectorworker.h
)
source_group("Data" FILES sources/Data/Chunk.h sources/Data/DetectorData.h)
source_group("Helpers" FILES sources/Helpers/crc8helper.cpp sources/Helpers/crc8helper.h)
source_group("Interfaces for the tests" FILES sources/Interfaces/IDataLogger.h sources/Interfaces/IDetectorWorker.h)
