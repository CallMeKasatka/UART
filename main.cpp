#include <iostream>
#include <cstdint>
#include "DetectorFacade/detectorworker.h"

using namespace std;

int main() {
    DetectorWorker worker;
    worker.addDetector(1, 5);
    worker.addDetector(2, 3);

    uint8_t data1[5] = {1, 2, 3, 4, 5};
    uint8_t data2[3] = {10, 20, 30};

    worker.updateDetectorData(1, data2, 3);
    worker.updateDetectorData(2, data2, 3);

    DetectorData d1 = worker.getDetectorData(1);
    DetectorData d2 = worker.getDetectorData(2);

    worker.invalidateAll();
    d1 = worker.getDetectorData(1);
    cout<< d1.isValid << endl;

    return 0;
}
