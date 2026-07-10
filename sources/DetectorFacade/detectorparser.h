#ifndef DETECTORPARSER_H
#define DETECTORPARSER_H

#include "sources/DetectorFacade/detectorworker.h"
#include "sources/DetectorFacade/datalogger.h"
#include "sources/DetectorFacade/chunkparser.h"
#include "sources/Data/DetectorData.h"

class DetectorParser
{
public:
    DetectorParser();

    bool registerDetector(uint8_t id, uint8_t dataLength);
    void reset();
    void receiveByte(uint8_t byte);

    DetectorData getDetectorData(uint8_t id);

    // Специализированные геттеры (для обратной совместимости)
    bool getTemperature(int16_t* out);
    bool getFuelLevel(uint16_t* out);
    bool getDoorState(uint8_t* out);

    // Статистика
    uint32_t getTotalPackets() const;
    uint32_t getValidPackets() const;
    uint32_t getCrcErrors() const;
    uint32_t getLenErrors() const;
    uint32_t getUnknownTypeErrors() const;

private:
    DetectorWorker worker;
    DataLogger dataLogger;
    ChunkParser chunkParser;
};

#endif // DETECTORPARSER_H
