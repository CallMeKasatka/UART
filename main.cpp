#include <iostream>
#include <cstdint>
#include <iomanip>
#include "DetectorFacade/detectorparser.h"

using namespace std;

static const uint8_t test_stream[] = {
    0x00, 0xFF, 0x55,
    0xAA, 0x03, 0x01, 0xEB, 0x00, 0x85,
    0xAA, 0x12, 0xAB, 0xCD,
    0xAA, 0x03, 0x02, 0xDC, 0x05, 0xB1,
    0x01, 0x02, 0x03,
    0xAA, 0x02, 0x03, 0x01, 0xEE,
    0xAA, 0x03, 0x01, 0xD0, 0xFF, 0x18,
    0x00, 0x00
};

int main() {
    DetectorParser parser;
    parser.registerDetector(0x01, 2);
    parser.registerDetector(0x02, 2);
    parser.registerDetector(0x03, 1);

    for (size_t i = 0; i < sizeof(test_stream); ++i) {
        parser.receiveByte(test_stream[i]);
    }

    // Используем специализированные геттеры
    int16_t temp;
    uint16_t fuel;
    uint8_t door;
    bool t_valid = parser.getTemperature(&temp);
    bool f_valid = parser.getFuelLevel(&fuel);
    bool d_valid = parser.getDoorState(&door);

    cout << "Temperature: " << (t_valid ? to_string(temp/10.0f) + " °C" : "no data") << endl;
    cout << "Fuel: " << (f_valid ? to_string(fuel) + " ml" : "no data") << endl;
    cout << "Door: " << (d_valid ? (door ? "open" : "closed") : "no data") << endl;

    // Универсальный доступ через DetectorData
    DetectorData d = parser.getDetectorData(0x01);
    cout << "\nRaw data for sensor 0x01: ";
    if (d.isValid) {
        cout << hex;
        for (int i = 0; i < d.length; ++i)
            cout << setw(2) << setfill('0') << (int)d.data[i] << " ";
        cout << dec;
    } else {
        cout << "invalid";
    }
    cout << endl;

    cout << "\nStatistics:\n"
         << "Total packets: " << parser.getTotalPackets() << "\n"
         << "Valid: " << parser.getValidPackets() << "\n"
         << "CRC errors: " << parser.getCrcErrors() << "\n"
         << "Length errors: " << parser.getLenErrors() << "\n"
         << "Unknown type errors: " << parser.getUnknownTypeErrors() << "\n";

    return 0;
}
