#ifndef DETECTORDATA_H
#define DETECTORDATA_H

#include <cstdint>

struct DetectorData {
    uint8_t* data;
    uint8_t length;
    bool isValid;
};

#endif // DETECTORDATA_H
