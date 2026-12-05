
#include "fault_detector.h"

FaultDetector::FaultDetector() {
    thresholds = ThresholdConfig{};
}

FaultDetector::FaultDetector(const ThresholdConfig& config) {
    thresholds = config;
}

std::string FaultDetector::checkSensor(const Sensor& sensor) const {

    double reading = sensor.getReading();
    std::string type = sensor.getSensorType();

    if (type == "Temperature") {
        if (reading >= thresholds.temperatureCritical)
            return "CRITICAL";
        if (reading >= thresholds.temperatureWarning)
            return "WARNING";
    }
    else if (type == "Pressure") {
        if (reading >= thresholds.pressureCritical)
            return "CRITICAL";
        if (reading >= thresholds.pressureWarning)
            return "WARNING";
    }
    else if (type == "Vibration") {
        if (reading >= thresholds.vibrationCritical)
            return "CRITICAL";
        if (reading >= thresholds.vibrationWarning)
            return "WARNING";
    }

    return "NORMAL";
}

