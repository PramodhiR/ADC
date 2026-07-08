# ADC
# ADC Sensor Data Analysis

## Project Description

This project is a C99 command-line application that reads ADC sensor data from a binary file, validates the file header, processes sensor records, and generates analysis results.

## Features

- Reads ADC sensor records from a binary file
- Validates the binary file header
- Uses dynamic memory allocation
- Converts 12-bit ADC values to voltage
- Calculates mean voltage for each channel
- Calculates minimum and maximum voltage
- Calculates standard deviation
- Detects overvoltage events
- Detects undervoltage events
- Detects sensor fault flags
- Checks sequence-number integrity
- Writes analysis results to `results.txt`

## Project Structure

- `main.c` - Controls the main program workflow
- `adc.c` and `adc.h` - ADC structures and voltage conversion
- `io.c` and `io.h` - Binary file input and results output
- `stats.c` and `stats.h` - Statistics, fault detection, and integrity checking

## Build

This project uses C99 and CMake.

```bash
cmake -S . -B build
cmake --build build
```

## Run

Run the program using the binary filename as a command-line argument:

```bash
ADC.exe adc_sensor_log.bin
```

The program analyses the data and creates:

```text
results.txt
```

The results file contains per-channel statistics, fault counts, and sequence integrity findings.

## Dataset

The supplied binary dataset is not included in this repository. Place `adc_sensor_log.bin` in the program working directory before running the application.
