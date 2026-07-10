#ifndef CHUNKPARSER_H
#define CHUNKPARSER_H

#include "sources/Data/Chunk.h"
#include "sources/Data/DetectorData.h"
#include "sources/DetectorFacade/detectorworker.h"
#include "sources/DetectorFacade/datalogger.h"
#include "sources/Helpers/crc8helper.h"

class ChunkParser
{
public:
    ChunkParser(DetectorWorker& worker, DataLogger& dataLogger);
    void reset();
    void receiveByte(uint8_t byte);

private:
    DetectorWorker& worker;
    DataLogger& dataLogger;

    Chunk chunk;
    uint8_t chunkLen;
    uint8_t chunkType;
    uint8_t chunkData[254];
    uint8_t dataIndex;
    uint8_t receivedCRC;

    void resetParser();
    void parseChunk(uint8_t type, const uint8_t* data, uint8_t len);
};

#endif // CHUNKPARSER_H
