
# Sensor Monitoring and Fault Detection System

A C++ project I made to practise software development and explore how sensor monitoring works.

The program reads temperature, pressure and vibration readings from a text file and checks whether they are within set limits. It then labels each reading as NORMAL, WARNING or CRITICAL.

### Features
- Reads sensor data from a file.
- Checks readings against warning and critical thresholds.
- Detects invalid data and duplicate sensor IDs.
- Displays the status of each sensor.
- Shows a summary of all readings.
- Handles errors when the input data is incorrect.

### Built with
- C++
- Object-oriented programming
- File handling
- Standard C++ libraries

### Testing
I wrote a separate test suite covering the fault detection and data validation.

**21 tests passed. 0 failed.**

### Files
- `main.cpp` – main program
- `sensor.h` and `sensor.cpp` – sensor class
- `fault_detector.h` and `fault_detector.cpp` – fault detection
- `threshold_config.h` – sensor thresholds
- `csv_reader.h` and `csv_reader.cpp` – reading and checking input data
- `sensor_data.txt` – sample readings
- `tests.txt` – test suite

The thresholds are examples for testing and are not real industrial safety limits.

