
#ifndef FAULT_DETECTOR_H
#define FAULT_DETECTOR_H

#include "sensor.h"
#include "threshold_config.h"
#include <string>

class FaultDetector {
private:
    ThresholdConfig thresholds;

public:
    FaultDetector();
    FaultDetector(const ThresholdConfig& config);

    std::string checkSensor(const Sensor& sensor) const;
};

#endif

