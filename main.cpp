#include "sources/Data/GlobalDataLength.h"

#include <iostream>
#include <cstdint>
#include <iomanip>

// Раскомментировать, чтобы запустить тесты
#include <gtest/gtest.h>
#include <gmock/gmock.h>

int main(int argc, char** argv) {
    if(globalDataLength > 255){
        return -1;
    }
    ::testing::InitGoogleTest(&argc, argv);
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}

//Раскомментировать, чтобы запустить в отладке

/*#include "sources/DetectorFacade/detectorparser.h"
#include "sources/Data/GlobalDataLength.h"

using namespace std;

static const uint8_t test_stream[] = {
    0x00, 0xFF, 0x55,

    // 1. Температура 23.5 °C (0xEB00) – CRC 0x85
    0xAA, 0x03, 0x01, 0xEB, 0x00, 0x85,

    // 2. Топливо 1500 ml (0x05DC) – CRC 0xB1
    0xAA, 0x03, 0x02, 0xDC, 0x05, 0xB1,

    0x01, 0x02, 0x03, // мусор

    // 3. Дверь открыта (0x01) – CRC 0xEE
    0xAA, 0x02, 0x03, 0x01, 0xEE,

    // 4. Температура -4.8 °C (0xFFD0) – CRC 0x18
    0xAA, 0x03, 0x01, 0xD0, 0xFF, 0x18,

    // 5. Температура 12.3 °C (0x007B) – CRC 0x64
    0xAA, 0x03, 0x01, 0x7B, 0x00, 0x64,

    // 6. Пакет с ошибкой CRC (CRC = 0x00 вместо 0x85)
    0xAA, 0x03, 0x01, 0xEB, 0x00, 0x00,

    // 7. Неизвестный тип 0xFF (payload 0x01) – CRC 0x06
    0xAA, 0x02, 0xFF, 0x01, 0x06,

    // 8. Топливо 1000 ml (0x03E8) – CRC 0x0E
    0xAA, 0x03, 0x02, 0xE8, 0x03, 0x0E
};

int main() {
    if(globalDataLength > 255){
        return -1;
    }

    DetectorParser parser;
    parser.registerDetector(0x01, 2);
    parser.registerDetector(0x02, 2);
    parser.registerDetector(0x03, 1);

    for (size_t i = 0; i < sizeof(test_stream); ++i) {
        parser.receiveByte(test_stream[i]);
    }

    // Финальные значения
    int16_t temp;
    uint16_t fuel;
    uint8_t door;
    bool t_valid = parser.getTemperature(&temp);
    bool f_valid = parser.getFuelLevel(&fuel);
    bool d_valid = parser.getDoorState(&door);

    cout << "\n=== Final values ===" << endl;
    cout << "Temperature: " << (t_valid ? to_string(temp/10.0f) + " °C" : "no data") << endl;
    cout << "Fuel: " << (f_valid ? to_string(fuel) + " ml" : "no data") << endl;
    cout << "Door: " << (d_valid ? (door ? "open" : "closed") : "no data") << endl;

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
}*/
