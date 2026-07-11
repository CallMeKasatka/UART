#include "sources/Data/GlobalDataLength.h"
#include "sources/DetectorFacade/detectorparser.h"

#include <sstream>
#include <iostream>
#include <cstdint>
#include <iomanip>

int main(int argc, char* argv[]) {
    DetectorParser parser;
    parser.registerDetector(0x01, 2);
    parser.registerDetector(0x02, 2);
    parser.registerDetector(0x03, 1);

    std::cin >> std::noskipws;
    uint8_t byte;
    while (std::cin >> byte) {
        parser.receiveByte(byte);
    }

    int16_t temp;
    uint16_t fuel;
    uint8_t door;
    bool t_valid = parser.getTemperature(&temp);
    bool f_valid = parser.getFuelLevel(&fuel);
    bool d_valid = parser.getDoorState(&door);

    std::cout << "=== Final values ===" << std::endl;

    // Форматируем температуру с одной десятичной
    if (t_valid) {
        float temp_c = temp / 10.0f;
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << temp_c << " °C";
        std::cout << "Temperature: " << oss.str() << std::endl;
    } else {
        std::cout << "Temperature: no data" << std::endl;
    }

    if (f_valid) {
        std::cout << "Fuel: " << fuel << " ml" << std::endl;
    } else {
        std::cout << "Fuel: no data" << std::endl;
    }

    if (d_valid) {
        std::cout << "Door: " << (door ? "open" : "closed") << std::endl;
    } else {
        std::cout << "Door: no data" << std::endl;
    }

    std::cout << "Total packets: " << parser.getTotalPackets() << std::endl;
    std::cout << "Valid packets: " << parser.getValidPackets() << std::endl;
    std::cout << "CRC errors: " << parser.getCrcErrors() << std::endl;
    std::cout << "Len errors: " << parser.getLenErrors() << std::endl;
    std::cout << "Unknown errors: " << parser.getUnknownTypeErrors() << std::endl;

    return 0;
}
