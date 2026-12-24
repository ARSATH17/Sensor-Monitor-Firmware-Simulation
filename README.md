# Sensor Monitor – Firmware Simulation

## 1. Project Overview

This project demonstrates a simulated sensor monitoring system using C programming.

The program reads sensor data from a CSV file, compares sensor values with their threshold values, and generates a simulated sensor state.

The project is developed as part of the SWYNEX Technologies Embedded Systems Internship – Task 02.

## 2. Objectives

- Read sensor data from a CSV file.
- Simulate sensor monitoring logic.
- Compare sensor values with threshold values.
- Generate NORMAL and ALERT states.
- Validate empty and invalid inputs.
- Generate simulation output in CSV format.

## 3. Technologies Used

- Programming Language: C
- Compiler: GCC 16.2.0
- Code Editor: Visual Studio Code
- Operating System: Windows
- Data Format: CSV

## 4. Project Structure

```text
Embedded Systems internship task-2/
│
├── input/
│   ├── practice-data.csv
│   └── data-dictionary.csv
│
├── src/
│   └── sensor_simulator.c
│
├── output/
│   ├── simulation-output.csv
│   ├── empty-output.csv
│   └── invalid-output.csv
│
├── validation/
│   ├── empty-test.csv
│   ├── invalid-test.csv
│   └── validation-results.csv
│
├── evidence/
│
└── README.md
```

## 5. Simulation Logic

The simulator reads the following six fields:

- sample_id
- timestamp
- sensor
- value
- threshold
- status

### Threshold Conditions

- If value <= threshold, the simulated state is NORMAL.
- If value > threshold, the simulated state is ALERT.
- Negative sensor values and thresholds are rejected.
- Empty input files are rejected.
- Invalid records are rejected.

## 6. Compilation Instructions

Open the project folder in PowerShell and run:

```powershell
& "C:\msys64\ucrt64\bin\gcc.exe" ".\src\sensor_simulator.c" -o ".\sensor_simulator.exe"
```

## 7. Execution Instructions

Run the simulator using:

```powershell
& ".\sensor_simulator.exe" ".\input\practice-data.csv" ".\output\simulation-output.csv"
```

The generated CSV file will be saved in the output folder.

## 8. Simulation Results

The practice dataset contains 24 synthetic sensor records.

Observed execution results:

- Total records processed: 24
- NORMAL records: 11
- ALERT records: 13

The simulator successfully generated the output CSV file.

## 9. Validation Testing

The following validation cases were performed:

| Test ID | Test Case | Expected Result |
|---|---|---|
| T01 | Normal input | 24 records processed |
| T02 | Empty input | Empty input error |
| T03 | Negative sensor value | Constraint violation error |

Detailed observed results are available in `validation/validation-results.csv`.

## 10. Assumptions

- All practice records are synthetic.
- The original input data is preserved.
- The simulator generates a separate output file.
- The threshold comparison determines the simulated state.
- Units are not assumed because they are not specified in the supplied data.

## 11. Limitations

- This is a software-based simulation.
- No physical sensors or microcontrollers are connected.
- The program uses CSV files as input.
- This project is not intended for real-world production monitoring.

## 12. Conclusion

This project demonstrates basic embedded firmware simulation concepts using C programming.

It includes CSV file handling, sensor threshold comparison, input validation, and generation of simulated sensor states.