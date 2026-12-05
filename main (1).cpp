
#include <iostream>
#include <vector>
#include <string>
#include <exception>

#include "sensor.h"
#include "fault_detector.h"
#include "csv_reader.h"

int main() {
    CSVReader reader;
    FaultDetector detector;

    try {
        std::vector<Sensor> sensors =
            reader.readSensors("sensor_data.txt");

        int normalCount = 0;
        int warningCount = 0;
        int criticalCount = 0;

        std::cout << "====================================\n";
        std::cout << "     SENSOR MONITORING SYSTEM\n";
        std::cout << "====================================\n\n";

        std::cout << "SENSOR MONITORING REPORT\n\n";

        for (const Sensor& sensor : sensors) {
            std::string status = detector.checkSensor(sensor);

            std::cout << "Sensor ID: "
                      << sensor.getSensorID() << "\n";

            std::cout << "Type: "
                      << sensor.getSensorType() << "\n";

            std::cout << "Reading: "
                      << sensor.getReading() << " "
                      << sensor.getUnit() << "\n";

            std::cout << "Status: "
                      << status << "\n";

            std::cout << "------------------------------------\n";

            if (status == "NORMAL") {
                normalCount++;
            }
            else if (status == "WARNING") {
                warningCount++;
            }
            else if (status == "CRITICAL") {
                criticalCount++;
            }
        }

        std::cout << "\n====================================\n";
        std::cout << "       MONITORING SUMMARY\n";
        std::cout << "====================================\n";

        std::cout << "Total sensors: " << sensors.size() << "\n";
        std::cout << "Normal: " << normalCount << "\n";
        std::cout << "Warnings: " << warningCount << "\n";
        std::cout << "Critical: " << criticalCount << "\n";

        if (criticalCount > 0) {
            std::cout << "\nALERT: Critical sensor readings detected!\n";
        }
        else if (warningCount > 0) {
            std::cout << "\nNOTICE: Warning readings detected.\n";
        }
        else {
            std::cout << "\nAll sensors operating normally.\n";
        }
    }
    catch (const std::exception& error) {
        std::cerr << "\nSYSTEM ERROR: "
                  << error.what() << "\n";

        return 1;
    }

    return 0;
}
