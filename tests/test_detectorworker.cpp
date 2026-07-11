#include <gtest/gtest.h>
#include "sources/DetectorFacade/detectorworker.h"

TEST(DetectorWorkerTest, AddDetector) {
    DetectorWorker w;
    EXPECT_TRUE(w.addDetector(1, 2));
    EXPECT_FALSE(w.addDetector(1, 2));
    EXPECT_FALSE(w.addDetector(2, 0));
}

TEST(DetectorWorkerTest, UpdateAndGet) {
    DetectorWorker w;
    w.addDetector(1, 2);
    uint8_t data[] = {0x12, 0x34};
    EXPECT_TRUE(w.updateDetectorData(1, data, 2));
    DetectorData d = w.getDetectorData(1);
    EXPECT_TRUE(d.isValid);
    EXPECT_EQ(d.length, 2);
    EXPECT_EQ(d.data[0], 0x12);
    EXPECT_EQ(d.data[1], 0x34);
}

TEST(DetectorWorkerTest, Invalidate) {
    DetectorWorker w;
    w.addDetector(1, 1);
    uint8_t data[] = {0x55};
    w.updateDetectorData(1, data, 1);
    w.invalidateAll();
    DetectorData d = w.getDetectorData(1);
    EXPECT_FALSE(d.isValid);
}
