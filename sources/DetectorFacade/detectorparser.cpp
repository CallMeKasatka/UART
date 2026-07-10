#include "detectorparser.h"

DetectorParser::DetectorParser()
    : chunkParser(worker, dataLogger)
{

}

bool DetectorParser::registerDetector(uint8_t id, uint8_t dataLength)
{
    return worker.addDetector(id, dataLength);
}

void DetectorParser::reset()
{
    worker.invalidateAll();
    dataLogger.reset();
    chunkParser.reset();
}

void DetectorParser::receiveByte(uint8_t byte)
{
    chunkParser.receiveByte(byte);
}

DetectorData DetectorParser::getDetectorData(uint8_t id)
{
    return worker.getDetectorData(id);
}

bool DetectorParser::getTemperature(int16_t *out)
{
    DetectorData d = getDetectorData(0x01);
    if (!d.isValid || d.length != 2) return false;
    uint16_t raw = static_cast<uint16_t>(d.data[0] | (d.data[1] << 8));
    *out = static_cast<int16_t>(raw);
    return true;
}

bool DetectorParser::getFuelLevel(uint16_t *out)
{
    DetectorData d = getDetectorData(0x02);
    if (!d.isValid || d.length != 2) return false;
    *out = static_cast<uint16_t>(d.data[0] | (d.data[1] << 8));
    return true;
}

bool DetectorParser::getDoorState(uint8_t *out)
{
    DetectorData d = getDetectorData(0x03);
    if (!d.isValid || d.length != 1) return false;
    *out = d.data[0];
    return true;
}

uint32_t DetectorParser::getTotalPackets() const {
    return dataLogger.getTotalPackets();
}

uint32_t DetectorParser::getValidPackets() const {
    return dataLogger.getValidPackets();
}

uint32_t DetectorParser::getCrcErrors() const {
    return dataLogger.getCrcErrors();
}

uint32_t DetectorParser::getLenErrors() const {
    return dataLogger.getLenErrors();
}

uint32_t DetectorParser::getUnknownTypeErrors() const {
    return dataLogger.getUnknownTypeErrors();
}



