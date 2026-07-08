#ifndef CRC8HELPER_H
#define CRC8HELPER_H

#include <stdint.h>

class Crc8Calculator {
public:
    static const uint8_t init = 0x00;
    static const uint8_t polynomialConstanta = 0x07;

    static uint8_t soloByteCRC8(uint8_t crc, uint8_t data);

    static uint8_t allChunkCRC8(const uint8_t* data, uint8_t len);
};

#endif // CRC8HELPER_H
