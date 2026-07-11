#include "datalogger.h"

void DataLogger::reset() {
    totalPackets = 0;
    validPackets = 0;
    crcErrors = 0;
    lenErrors = 0;
    unknownErrors = 0;
}

void DataLogger::countTotalPacket() {
    ++totalPackets;
}

void DataLogger::countValidPacket() {
    ++validPackets;
}

void DataLogger::countCrcError() {
    ++crcErrors;
}

void DataLogger::countLenError() {
    ++lenErrors;
}

void DataLogger::countUnknownError() {
    ++unknownErrors;
}

uint32_t DataLogger::getTotalPackets() const {
    return totalPackets;
}

uint32_t DataLogger::getValidPackets() const {
    return validPackets;
}

uint32_t DataLogger::getCrcErrors() const {
    return crcErrors;
}

uint32_t DataLogger::getLenErrors() const {
    return lenErrors;
}

uint32_t DataLogger::getUnknownTypeErrors() const {
    return unknownErrors;
}

