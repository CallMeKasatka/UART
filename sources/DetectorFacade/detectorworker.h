#ifndef DETECTORWORKER_H
#define DETECTORWORKER_H

#include <vector>
#include <stdint.h>
#include <algorithm>

#include "sources/Interfaces/IDetectorWorker.h"
#include "sources/Data/GlobalDataLength.h"

struct DetectorTempData {
    DetectorTempData(uint8_t id, uint8_t dataLength)
        :id(id), dataLength(dataLength) {}
    uint8_t id;
    uint8_t dataLength;
    uint8_t data[globalDataLength] = {0};
    bool isValid = false;
};

class DetectorWorker : public IDetectorWorker {
public:
    DetectorWorker() = default;

    bool addDetector(uint8_t id, uint8_t length) override;
    bool updateDetectorData(uint8_t id, const uint8_t* data, uint8_t length) override;
    void invalidateAll() override;
    DetectorData getDetectorData(uint8_t id) override;
    int getDetectorIndexById(uint8_t id) const override;

private:
    std::vector<DetectorTempData> vecDetectors;
};

#endif
