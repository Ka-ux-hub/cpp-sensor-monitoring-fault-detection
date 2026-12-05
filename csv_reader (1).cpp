
#include "csv_reader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <set>
#include <cmath>

namespace {

std::string trim(const std::string& value) {
    const std::string whitespace = " \t\r\n";

    size_t start = value.find_first_not_of(whitespace);

    if (start == std::string::npos) {
        return "";
    }

    size_t end = value.find_last_not_of(whitespace);

    return value.substr(start, end - start + 1);
}

std::vector<std::string> splitCSVLine(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;

    while (std::getline(stream, field, ',')) {
        fields.push_back(trim(field));
    }

    if (!line.empty() && line.back() == ',') {
        fields.push_back("");
    }

    return fields;
}

}

std::vector<Sensor> CSVReader::readSensors(
    const std::string& filename) {

    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Could not open input file: " + filename
        );
    }

    std::vector<Sensor> sensors;
    std::set<std::string> sensorIDs;

    std::string line;
    int lineNumber = 0;

    if (!std::getline(file, line)) {
        throw std::runtime_error("CSV file is empty.");
    }

    lineNumber++;

    if (trim(line) != "SensorID,Type,Reading,Unit") {
        throw std::runtime_error(
            "Invalid CSV header."
        );
    }

    while (std::getline(file, line)) {

        lineNumber++;

        if (trim(line).empty()) {
            continue;
        }

        std::vector<std::string> fields =
            splitCSVLine(line);

        if (fields.size() != 4) {
            throw std::runtime_error(
                "Expected four fields on line " +
                std::to_string(lineNumber)
            );
        }

        std::string id = fields[0];
        std::string type = fields[1];
        std::string readingText = fields[2];
        std::string unit = fields[3];

        if (id.empty() || type.empty() ||
            readingText.empty() || unit.empty()) {

            throw std::runtime_error(
                "Missing field on line " +
                std::to_string(lineNumber)
            );
        }

        if (!sensorIDs.insert(id).second) {
            throw std::runtime_error(
                "Duplicate sensor ID on line " +
                std::to_string(lineNumber)
            );
        }

        std::string expectedUnit;

        if (type == "Temperature") {
            expectedUnit = "C";
        }
        else if (type == "Pressure") {
            expectedUnit = "bar";
        }
        else if (type == "Vibration") {
            expectedUnit = "mm/s";
        }
        else {
            throw std::runtime_error(
                "Unknown sensor type on line " +
                std::to_string(lineNumber)
            );
        }

        if (unit != expectedUnit) {
            throw std::runtime_error(
                "Incorrect measurement unit on line " +
                std::to_string(lineNumber)
            );
        }

        double reading;

        try {
            size_t position = 0;
            reading = std::stod(readingText, &position);

            if (position != readingText.size() ||
                !std::isfinite(reading)) {

                throw std::runtime_error("Invalid reading");
            }
        }
        catch (...) {
            throw std::runtime_error(
                "Invalid numerical value on line " +
                std::to_string(lineNumber)
            );
        }

        if (reading < 0) {
            throw std::runtime_error(
                "Negative reading on line " +
                std::to_string(lineNumber)
            );
        }

        sensors.emplace_back(id, type, reading, unit);
    }

    if (sensors.empty()) {
        throw std::runtime_error(
            "No valid sensor records found."
        );
    }

    return sensors;
}

