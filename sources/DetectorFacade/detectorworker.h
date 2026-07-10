#ifndef DETECTORWORKER_H
#define DETECTORWORKER_H

#include <vector>
#include <stdint.h>

#include "sources/Data/DetectorData.h"

using namespace std;

struct DetectorTempData{
    DetectorTempData(uint8_t id, uint8_t dataLength)
        :id(id), dataLength(dataLength){

    }

    uint8_t id;
    uint8_t dataLength;
    uint8_t data[255] = {0};
    bool isValid = false;
};

class DetectorWorker
{
public:
    explicit DetectorWorker();

    bool addDetector(uint8_t id, uint8_t length);
    bool updateDetectorData(uint8_t id, const uint8_t* data, uint8_t length);

    void invalidateAll();

    vector<int8_t> getAllIds() const;

    DetectorData getDetectorData(uint8_t id);
    int getDetectorIndexById(uint8_t id) const;

private:
    bool correctDataChecker(uint8_t id, uint8_t length);

private:
    vector<DetectorTempData> vecDetectors;
};

#endif // DETECTORWORKER_H
