#ifndef DATALOGGER_H
#define DATALOGGER_H

#include <stdint.h>

class DataLogger
{
public:
    DataLogger() = default;

    void reset();
    void countTotalPacket();
    void countValidPacket();
    void countCrcError();
    void countLenError();
    void countUnknownError();

    uint32_t getTotalPackets() const;
    uint32_t getValidPackets() const;
    uint32_t getCrcErrors() const;
    uint32_t getLenErrors() const;
    uint32_t getUnknownTypeErrors() const;

private:
    uint32_t totalPackets = 0;
    uint32_t validPackets = 0;
    uint32_t crcErrors = 0;
    uint32_t lenErrors = 0;
    uint32_t unknownErrors = 0;
};

#endif // DATALOGGER_H
