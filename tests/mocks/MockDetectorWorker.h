#ifndef MOCKDETECTORWORKER_H
#define MOCKDETECTORWORKER_H

#include <gmock/gmock.h>
#include "sources/Interfaces/IDetectorWorker.h"

class MockDetectorWorker : public IDetectorWorker {
public:
    MOCK_METHOD(bool, addDetector, (uint8_t, uint8_t), (override));
    MOCK_METHOD(bool, updateDetectorData, (uint8_t, const uint8_t*, uint8_t), (override));
    MOCK_METHOD(void, invalidateAll, (), (override));
    MOCK_METHOD(DetectorData, getDetectorData, (uint8_t), (override));
    MOCK_METHOD(int, getDetectorIndexById, (uint8_t), (const, override));
};

#endif
