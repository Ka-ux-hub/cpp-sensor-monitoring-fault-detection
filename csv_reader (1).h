
#ifndef CSV_READER_H
#define CSV_READER_H

#include "sensor.h"
#include <string>
#include <vector>

class CSVReader {
public:
    std::vector<Sensor> readSensors(const std::string& filename);
};

#endif
