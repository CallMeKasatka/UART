#include <gtest/gtest.h>
#include "sources/Helpers/crc8helper.h"

TEST(Crc8HelperTest, SoloByte) {
    uint8_t crc = Crc8Helper::init;
    crc = Crc8Helper::soloByteCRC8(crc, 0xAA);
    EXPECT_NE(crc, 0);
}

TEST(Crc8HelperTest, AllChunk) {
    uint8_t data[] = {0x03, 0x01, 0xEB, 0x00};
    uint8_t crc = Crc8Helper::allChunkCRC8(data, sizeof(data));
    EXPECT_EQ(crc, 0x85);
}
