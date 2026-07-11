#ifndef DATALOGGER_H
#define DATALOGGER_H

#include "sources/Interfaces/IDataLogger.h"

class DataLogger : public IDataLogger {
public:
    DataLogger() = default;

    void reset() override;
    void countTotalPacket() override;
    void countValidPacket() override;
    void countCrcError() override;
    void countLenError() override;
    void countUnknownError() override;

    uint32_t getTotalPackets() const override;
    uint32_t getValidPackets() const override;
    uint32_t getCrcErrors() const override;
    uint32_t getLenErrors() const override;
    uint32_t getUnknownTypeErrors() const override;

private:
    uint32_t totalPackets = 0;
    uint32_t validPackets = 0;
    uint32_t crcErrors = 0;
    uint32_t lenErrors = 0;
    uint32_t unknownErrors = 0;
};

#endif
