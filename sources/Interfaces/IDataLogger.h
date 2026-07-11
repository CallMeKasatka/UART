#ifndef IDATALOGGER_H
#define IDATALOGGER_H

#include <stdint.h>

class IDataLogger {
public:
    virtual ~IDataLogger() = default;
    virtual void reset() = 0;
    virtual void countTotalPacket() = 0;
    virtual void countValidPacket() = 0;
    virtual void countCrcError() = 0;
    virtual void countLenError() = 0;
    virtual void countUnknownError() = 0;
    virtual uint32_t getTotalPackets() const = 0;
    virtual uint32_t getValidPackets() const = 0;
    virtual uint32_t getCrcErrors() const = 0;
    virtual uint32_t getLenErrors() const = 0;
    virtual uint32_t getUnknownTypeErrors() const = 0;
};

#endif
