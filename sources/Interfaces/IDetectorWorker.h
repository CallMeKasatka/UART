#ifndef IDETECTORWORKER_H
#define IDETECTORWORKER_H

#include <stdint.h>
#include "sources/Data/DetectorData.h"

class IDetectorWorker {
public:
    virtual ~IDetectorWorker() = default;
    virtual bool addDetector(uint8_t id, uint8_t length) = 0;

    virtual bool updateDetectorData(uint8_t id, const uint8_t* data, uint8_t length) = 0;

    virtual void invalidateAll() = 0;

    virtual DetectorData getDetectorData(uint8_t id) = 0;

    virtual int getDetectorIndexById(uint8_t id) const = 0;
};

#endif
