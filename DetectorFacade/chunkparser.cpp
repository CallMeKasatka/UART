#include "chunkparser.h"
#include <iostream>
using namespace std;

ChunkParser::ChunkParser(DetectorWorker &worker, DataLogger &dataLogger)
    :worker(worker), dataLogger(dataLogger)
{

}

void ChunkParser::reset()
{
    resetParser();
    worker.invalidateAll();
}

void ChunkParser::receiveByte(uint8_t byte)
{
    switch (chunk) {
        case STX:
        if(byte == 0xAA){
            chunk = LEN;
            dataIndex = 0;
            receivedCRC = Crc8Helper::init;
        }
        break;
    case LEN:
        if(byte <= sizeof(chunkData) + 1){
            chunkLen = byte;
            receivedCRC = Crc8Helper::soloByteCRC8(receivedCRC, byte);
            chunk = TYPE;
        }
        else{
            dataLogger.countLenError();
            resetParser();
        }
        break;
    case TYPE:
        chunkType = byte;
        receivedCRC = Crc8Helper::soloByteCRC8(receivedCRC, byte);
        if(chunkLen == 1){
            chunk = CRC8;
        }
        else{
            chunk = PAYLOAD;
            dataIndex = 0;
        }
        break;
    case PAYLOAD:
        chunkData[dataIndex++] = byte;
        receivedCRC = Crc8Helper::soloByteCRC8(receivedCRC, byte);
        if(dataIndex == chunkLen - 1){
            chunk = CRC8;
        }
        break;
    case CRC8:
        dataLogger.countTotalPacket();
            std::cout << "DEBUG: received CRC = " << std::hex << (int)byte
                      << ", calculated = " << std::hex << (int)receivedCRC << std::dec << std::endl;
        if(byte == receivedCRC){
            dataLogger.countValidPacket();
            parseChunk(chunkType, chunkData, chunkLen - 1);
        }
        else{
            dataLogger.countCrcError();
        }
        resetParser();
        break;
    default:
        resetParser();
        break;
    }
}

void ChunkParser::resetParser()
{
    chunk = STX;
    dataIndex = 0;
    chunkLen = 0;
    chunkType = 0;
    chunkType = 0;
    receivedCRC = 0;

    for(int i = 0; i < static_cast<int>(sizeof(chunkData) + 1); i++){
        chunkData[i] = 0;
    }
}

void ChunkParser::parseChunk(uint8_t type, const uint8_t *data, uint8_t len)
{
    bool success = worker.updateDetectorData(type, data, len);
    if(success == false){
        dataLogger.countUnknownError();
    }
}
