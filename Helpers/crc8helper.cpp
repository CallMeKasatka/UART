#include "crc8helper.h"

uint8_t Crc8Calculator::soloByteCRC8(uint8_t crc, uint8_t data)
{
    crc ^= data;
    for (int i = 0; i < 8; ++i) {
        if (crc & 0x80){
            crc = (crc << 1) ^ polynomialConstanta;
        }
        else
            crc <<= 1;
    }
    return crc;
}

uint8_t Crc8Calculator::allChunkCRC8(const uint8_t *data, uint8_t len)
{
    uint8_t crc = init;
    for (uint8_t i = 0; i < len; ++i) {
        crc = soloByteCRC8(crc, data[i]);
    }
    return crc;
}
