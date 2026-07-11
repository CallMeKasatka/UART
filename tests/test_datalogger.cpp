#include <gtest/gtest.h>
#include "sources/DetectorFacade/datalogger.h"

TEST(DataLoggerTest, InitialState) {
    DataLogger logger;
    EXPECT_EQ(logger.getTotalPackets(), 0);
    EXPECT_EQ(logger.getValidPackets(), 0);
    EXPECT_EQ(logger.getCrcErrors(), 0);
    EXPECT_EQ(logger.getLenErrors(), 0);
    EXPECT_EQ(logger.getUnknownTypeErrors(), 0);
}

TEST(DataLoggerTest, Counters) {
    DataLogger logger;
    logger.countTotalPacket();
    logger.countValidPacket();
    logger.countCrcError();
    logger.countLenError();
    logger.countUnknownError();
    EXPECT_EQ(logger.getTotalPackets(), 1);
    EXPECT_EQ(logger.getValidPackets(), 1);
    EXPECT_EQ(logger.getCrcErrors(), 1);
    EXPECT_EQ(logger.getLenErrors(), 1);
    EXPECT_EQ(logger.getUnknownTypeErrors(), 1);
}

TEST(DataLoggerTest, Reset) {
    DataLogger logger;
    logger.countTotalPacket();
    logger.reset();
    EXPECT_EQ(logger.getTotalPackets(), 0);
}
