
#ifndef THRESHOLD_CONFIG_H
#define THRESHOLD_CONFIG_H

struct ThresholdConfig {
    double temperatureWarning = 75.0;
    double temperatureCritical = 90.0;

    double pressureWarning = 8.0;
    double pressureCritical = 10.0;

    double vibrationWarning = 10.0;
    double vibrationCritical = 15.0;
};

#endif
