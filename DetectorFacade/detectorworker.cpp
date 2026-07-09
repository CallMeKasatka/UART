#include "detectorworker.h"
using namespace std;
#include <iostream>
#include <cstdint>
#include <iomanip>

DetectorWorker::DetectorWorker()
{

}

bool DetectorWorker::addDetector(uint8_t id, uint8_t length)
{
    if(length == 0 || length > 255)
        return false;

    if(getDetectorIndexById(id) != -1)
        return false;

    vecDetectors.push_back(DetectorTempData(id, length));
    return true;
}

int DetectorWorker::getDetectorIndexById(uint8_t id) const
{
    for(int i = 0; i < static_cast<int>(vecDetectors.size()); i++){
        if(vecDetectors[i].id == id){
            return i;
        }
    }
    return -1;
}

bool DetectorWorker::correctDataChecker(uint8_t id, uint8_t length){
    if(length > 255 || length == 0 || getDetectorIndexById(id) != -1)
        return false;
    return true;
}

bool DetectorWorker::updateDetectorData(uint8_t id, const uint8_t *data, uint8_t length)
{
    int index = getDetectorIndexById(id);
    if (index == -1) return false;
    if (length != vecDetectors[index].dataLength) return false;

    std::copy(data, data + length, vecDetectors[index].data);
    vecDetectors[index].isValid = true;

    // --- ЛОГИРОВАНИЕ КАЖДОГО ОБНОВЛЕНИЯ ---
    std::cout << "[LOG] Detector 0x" << std::hex << (int)id << std::dec
              << " updated with " << (int)length << " bytes: ";
    for (uint8_t i = 0; i < length; ++i) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)data[i] << " ";
    }
    std::cout << std::dec << std::endl;

    return true;
}

void DetectorWorker::invalidateAll()
{
    for(auto& elem : vecDetectors){
        elem.isValid = false;
    }
}

DetectorData DetectorWorker::getDetectorData(uint8_t id)
{
    int index = getDetectorIndexById(id);

    if(index == -1){
        return DetectorData();
    }

    return {vecDetectors[index].data,
                vecDetectors[index].dataLength,
                vecDetectors[index].isValid};
}

