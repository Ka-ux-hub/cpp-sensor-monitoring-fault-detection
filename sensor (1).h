
#ifndef SENSOR_H
#define SENSOR_H

#include <string>

class Sensor {
private:
    std::string sensorID;
    std::string sensorType;
    double reading;
    std::string unit;

public:
    Sensor(std::string id, std::string type,
           double value, std::string measurementUnit);

    std::string getSensorID() const;
    std::string getSensorType() const;
    double getReading() const;
    std::string getUnit() const;
};

#endif
