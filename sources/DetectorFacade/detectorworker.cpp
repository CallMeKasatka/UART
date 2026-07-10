#include "detectorworker.h"

bool DetectorWorker::addDetector(uint8_t id, uint8_t length) {
    if(length == 0 || length > globalDataLength)
        return false;

    if(getDetectorIndexById(id) != -1)
        return false;

    vecDetectors.push_back(DetectorTempData(id, length));
    return true;
}

int DetectorWorker::getDetectorIndexById(uint8_t id) const {
    for (int i = 0; i < static_cast<int>(vecDetectors.size()); ++i){
        if (vecDetectors[i].id == id){
            return i;
        }
    }
    return -1;
}

bool DetectorWorker::updateDetectorData(uint8_t id, const uint8_t* data, uint8_t length) {
    int idx = getDetectorIndexById(id);
    if (idx == -1){
        return false;
    }
    if (length != vecDetectors[idx].dataLength){
        return false;
    }
    std::copy(data, data + length, vecDetectors[idx].data);
    vecDetectors[idx].isValid = true;
    return true;
}

void DetectorWorker::invalidateAll() {
    for (auto& d : vecDetectors)
        d.isValid = false;
}

DetectorData DetectorWorker::getDetectorData(uint8_t id) {
    int index = getDetectorIndexById(id);
    if (index == -1){
        return DetectorData();
    }
    return DetectorData(vecDetectors[index].data,
                        vecDetectors[index].dataLength,
                        vecDetectors[index].isValid);
}
