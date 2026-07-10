#include "chunkparser.h"

ChunkParser::ChunkParser(IDetectorWorker& w, IDataLogger& l)
    : worker(w), logger(l) {}

void ChunkParser::reset() {
    resetParser();
    worker.invalidateAll();
}

void ChunkParser::receiveByte(uint8_t byte) {
    switch (chunk) {
        case STX:
            if (byte == 0xAA) {
                chunk = LEN;
                dataIndex = 0;
                receivedCRC = Crc8Helper::init;
            }
            break;
        case LEN:
            if (byte >= 1 && byte <= sizeof(chunkData) + 1) {
                chunkLen = byte;
                receivedCRC = Crc8Helper::soloByteCRC8(receivedCRC, byte);
                chunk = TYPE;
            } else {
                logger.countLenError();
                resetParser();
            }
            break;
        case TYPE:
            chunkType = byte;
            receivedCRC = Crc8Helper::soloByteCRC8(receivedCRC, byte);
            if (chunkLen == 1)
                chunk = CRC8;
            else {
                chunk = PAYLOAD;
                dataIndex = 0;
            }
            break;
        case PAYLOAD:
            chunkData[dataIndex++] = byte;
            receivedCRC = Crc8Helper::soloByteCRC8(receivedCRC, byte);
            if (dataIndex == chunkLen - 1)
                chunk = CRC8;
            break;
        case CRC8: {
            logger.countTotalPacket();
            if (byte == receivedCRC) {
                logger.countValidPacket();
                parseChunk(chunkType, chunkData, chunkLen - 1);
            } else {
                logger.countCrcError();
            }
            resetParser();
            break;
        }
        default:
            resetParser();
            break;
    }
}

void ChunkParser::resetParser() {
    chunk = STX;
    dataIndex = 0;
    chunkLen = 0;
    chunkType = 0;
    receivedCRC = 0;
    for (size_t i = 0; i < sizeof(chunkData); ++i) chunkData[i] = 0;
}

void ChunkParser::parseChunk(uint8_t type, const uint8_t* data, uint8_t len) {
    if (!worker.updateDetectorData(type, data, len))
        logger.countUnknownError();
}
