#ifndef CHUNKPARSER_H
#define CHUNKPARSER_H

#include "sources/Data/Chunk.h"
#include "sources/Interfaces/IDetectorWorker.h"
#include "sources/Interfaces/IDataLogger.h"
#include "sources/Helpers/crc8helper.h"
#include "sources/Data/GlobalDataLength.h"

class ChunkParser {
public:
    ChunkParser(IDetectorWorker& worker, IDataLogger& logger);
    void reset();
    void receiveByte(uint8_t byte);

private:
    IDetectorWorker& worker;
    IDataLogger& logger;

    Chunk chunk = STX;
    uint8_t chunkLen = 0;
    uint8_t chunkType = 0;
    uint8_t chunkData[globalDataLength] = {0};
    uint8_t dataIndex = 0;
    uint8_t receivedCRC = 0;

    void resetParser();
    void parseChunk(uint8_t type, const uint8_t* data, uint8_t len);
};

#endif
