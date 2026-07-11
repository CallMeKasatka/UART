#include <gtest/gtest.h>
#include "sources/DetectorFacade/detectorparser.h"

TEST(DetectorParserTest, RegisterAndGetData) {
    DetectorParser parser;
    parser.registerDetector(0x01, 2);
    parser.registerDetector(0x02, 2);
    parser.registerDetector(0x03, 1);

    uint8_t packet[] = {0xAA, 0x03, 0x01, 0xEB, 0x00, 0x85};
    for (uint8_t b : packet) parser.receiveByte(b);

    int16_t temp;
    EXPECT_TRUE(parser.getTemperature(&temp));
    EXPECT_EQ(temp, 235);

    uint16_t fuel;
    uint8_t door;
    EXPECT_FALSE(parser.getFuelLevel(&fuel));
    EXPECT_FALSE(parser.getDoorState(&door));
}

TEST(DetectorParserTest, Statistics) {
    DetectorParser parser;
    parser.registerDetector(0x01, 2);

    uint8_t packet[] = {0xAA, 0x03, 0x01, 0xEB, 0x00, 0x85};
    for (uint8_t b : packet) parser.receiveByte(b);

    EXPECT_EQ(parser.getTotalPackets(), 1);
    EXPECT_EQ(parser.getValidPackets(), 1);
    EXPECT_EQ(parser.getCrcErrors(), 0);
}
