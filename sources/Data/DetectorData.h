#ifndef DETECTORDATA_H
#define DETECTORDATA_H

#include <cstdint>

struct DetectorData {
    DetectorData() = default;
    DetectorData(uint8_t* data, uint8_t length, bool isValid)
        :data(data), length(length), isValid(isValid){}
    uint8_t* data{nullptr};
    uint8_t length{0};
    bool isValid{false};
};

#endif // DETECTORDATA_H
