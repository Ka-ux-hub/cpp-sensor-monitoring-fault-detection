
#include "sensor.h"
Sensor::Sensor(std::string id, std::string type,
               double value, std::string measurementUnit) {
    sensorID = id;
    sensorType = type;
    reading = value;
    unit = measurementUnit;
}

std::string Sensor::getSensorID() const {
    return sensorID;
}

std::string Sensor::getSensorType() const {
    return sensorType;
}

double Sensor::getReading() const {
    return reading;
}

std::string Sensor::getUnit() const {
    return unit;
}
