#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "sources/DetectorFacade/chunkparser.h"
#include "mocks/MockDataLogger.h"
#include "mocks/MockDetectorWorker.h"

using ::testing::_;
using ::testing::Return;

TEST(ChunkParserTest, ValidPacket) {
    MockDataLogger logger;
    MockDetectorWorker worker;
    ChunkParser parser(worker, logger);

    EXPECT_CALL(logger, countTotalPacket()).Times(1);
    EXPECT_CALL(logger, countValidPacket()).Times(1);
    EXPECT_CALL(worker, updateDetectorData(0x01, _, 2)).WillOnce(Return(true));

    uint8_t packet[] = {0xAA, 0x03, 0x01, 0xEB, 0x00, 0x85};
    for (uint8_t b : packet) parser.receiveByte(b);
}

TEST(ChunkParserTest, CrcError) {
    MockDataLogger logger;
    MockDetectorWorker worker;
    ChunkParser parser(worker, logger);

    EXPECT_CALL(logger, countTotalPacket()).Times(1);
    EXPECT_CALL(logger, countCrcError()).Times(1);
    EXPECT_CALL(worker, updateDetectorData(_, _, _)).Times(0);

    uint8_t packet[] = {0xAA, 0x03, 0x01, 0xEB, 0x00, 0x00};
    for (uint8_t b : packet) parser.receiveByte(b);
}

TEST(ChunkParserTest, LengthError) {
    MockDataLogger logger;
    MockDetectorWorker worker;
    ChunkParser parser(worker, logger);

    EXPECT_CALL(logger, countLenError()).Times(1);
    parser.receiveByte(0xAA);
    parser.receiveByte(0x00);
}

TEST(ChunkParserTest, UnknownType) {
    MockDataLogger logger;
    MockDetectorWorker worker;
    ChunkParser parser(worker, logger);

    EXPECT_CALL(logger, countTotalPacket()).Times(1);
    EXPECT_CALL(logger, countValidPacket()).Times(1);
    EXPECT_CALL(logger, countUnknownError()).Times(1);
    EXPECT_CALL(worker, updateDetectorData(0xFF, _, 1)).WillOnce(Return(false));

    uint8_t packet[] = {0xAA, 0x02, 0xFF, 0x01, 0x06};
    for (uint8_t b : packet) parser.receiveByte(b);
}

TEST(ChunkParserTest, GarbageBeforeSTX) {
    MockDataLogger logger;
    MockDetectorWorker worker;
    ChunkParser parser(worker, logger);

    EXPECT_CALL(logger, countTotalPacket()).Times(1);
    EXPECT_CALL(logger, countValidPacket()).Times(1);
    EXPECT_CALL(worker, updateDetectorData(0x01, _, 2)).WillOnce(Return(true));

    uint8_t stream[] = {0x01, 0x02, 0xAA, 0x03, 0x01, 0xEB, 0x00, 0x85};
    for (uint8_t b : stream) parser.receiveByte(b);
}
