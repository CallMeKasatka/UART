#ifndef MOCKDATALOGGER_H
#define MOCKDATALOGGER_H

#include <gmock/gmock.h>
#include "sources/Interfaces/IDataLogger.h"

class MockDataLogger : public IDataLogger {
public:
    MOCK_METHOD(void, reset, (), (override));
    MOCK_METHOD(void, countTotalPacket, (), (override));
    MOCK_METHOD(void, countValidPacket, (), (override));
    MOCK_METHOD(void, countCrcError, (), (override));
    MOCK_METHOD(void, countLenError, (), (override));
    MOCK_METHOD(void, countUnknownError, (), (override));
    MOCK_METHOD(uint32_t, getTotalPackets, (), (const, override));
    MOCK_METHOD(uint32_t, getValidPackets, (), (const, override));
    MOCK_METHOD(uint32_t, getCrcErrors, (), (const, override));
    MOCK_METHOD(uint32_t, getLenErrors, (), (const, override));
    MOCK_METHOD(uint32_t, getUnknownTypeErrors, (), (const, override));
};

#endif
