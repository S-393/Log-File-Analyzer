# Log File Analyzer Using C++ STL Containers

## Project Overview

The Log File Analyzer is a menu-driven C++ application that reads and analyzes server log files.

It processes log entries, extracts useful information, and provides different analysis options such as log-level frequency, top IP addresses, error log identification, keyword searching, and request counting within a specified time interval.

The project demonstrates practical applications of C++ Standard Template Library (STL) containers, file handling, string manipulation, and object-oriented programming.

## Features

- **Read Log Files:** Reads and processes log entries from `logfile.txt`.
- **Total Log Count:** Displays the total number of valid log entries.
- **Log-Level Analysis:** Counts INFO, WARN, and ERROR entries.
- **Top 3 IP Addresses:** Identifies the IP addresses generating the highest number of requests.
- **Error Log Filtering:** Displays all entries with the ERROR log level.
- **Keyword Search:** Performs case-insensitive searches across timestamps, log levels, IP addresses, and messages. Supports searching complete phrases.
- **Time-Based Analysis:** Counts requests within a specified start and end timestamp.
- **Input Validation:** Validates timestamps, IP addresses, log levels, and user inputs.
- **Error Handling:** Handles missing files, empty files, malformed entries, and invalid records.

## Technologies Used

- Programming Language: C++
- Standard: C++11 or later
- Compiler: GCC / G++
- Concepts: Object-Oriented Programming, File Handling, STL, Iterators, Algorithms, String Manipulation.

## STL Containers Used

| STL Container | Purpose |
|---|---|
| `vector` | Stores all valid log entries. |
| `map` | Maintains log-level frequency counts. |
| `unordered_map` | Maintains IP address request counts. |
| `multimap` | Stores log entries ordered by timestamp. |
| `string` | Stores and processes log information. |

## Project Structure

LogFileAnalyzer/
│
├── LogEntry.h
├── LogAnalyzer.h
├── LogAnalyzer.cpp
├── main.cpp
├── logfile.txt
└── README.md

### File Description

- **LogEntry.h:** Defines the structure containing timestamp, log level, IP address, and message.
- **LogAnalyzer.h:** Declares the LogAnalyzer class, its data members, and member functions.
- **LogAnalyzer.cpp:** Contains the implementation of log reading, validation, and analysis operations.
- **main.cpp:** Contains the menu-driven interface.
- **logfile.txt:** Contains the input log records.
- **README.md:** Provides project documentation.

## Log File Format

Each log entry follows this format:

YYYY-MM-DD HH:MM:SS LOG_LEVEL IP_ADDRESS MESSAGE


### Sample Input

2025-09-13 10:15:23 INFO 192.168.0.1 User login successful
2025-09-13 10:16:10 ERROR 192.168.0.2 Database connection failed
2025-09-13 10:16:45 WARN 192.168.0.3 Memory usage high
2025-09-13 10:17:30 INFO 192.168.0.1 File uploaded
2025-09-13 10:17:55 ERROR 192.168.0.2 Timeout occurred


## Compilation and Execution

### Prerequisites

- GCC / G++ compiler installed.
- Windows, Linux, or another environment supporting a C++11-compatible compiler.

### Step 1: Clone the Repository

git clone <https://github.com/S-393/Log-File-Analyzer.git>


### Step 2: Navigate to the Project Directory


cd LogFileAnalyzer


### Step 3: Compile the Program

make


### Step 4: Run the Program

**Windows PowerShell:**

powershell
.\analyzer.exe

**Linux:**

./analyzer

### Step 5: Clean Build Files

make clean

Make sure `logfile.txt` is present in the program's working directory.

## Application Menu

========== LOG FILE ANALYZER ==========

1. Display Total Logs
2. Analyze Log Level Frequency
3. Find Top 3 IP Addresses
4. Display Error Logs
5. Search Keyword
6. Requests Per Time Window
7. Exit

Enter your choice:


## Sample Output

### 1. Total Logs

Total Logs: 5

### 2. Log-Level Frequency

Log Level Frequency:

ERROR : 2
INFO : 2
WARN : 1

### 3. Top IP Addresses

Top 3 IP Addresses:

192.168.0.1 : 2
192.168.0.2 : 2
192.168.0.3 : 1


### 4. Error Logs

2025-09-13 10:16:10 ERROR 192.168.0.2 Database connection failed
2025-09-13 10:17:55 ERROR 192.168.0.2 Timeout occurred

## Learning Outcomes

Through this project, I gained practical experience in:

- Applying C++ STL containers to solve real-world data-processing problems.
- Implementing file handling using input file streams.
- Working with iterators and STL algorithms.
- Performing sorting, searching, and frequency counting.
- Validating structured log data.
- Developing menu-driven applications using OOP concepts.
- Handling invalid inputs and file-related errors.

## Future Enhancements

- Support additional log levels.
- Export analysis reports to CSV files.
- Add date-wise and IP-wise filtering.
- Support larger log files with improved processing efficiency.

## AUTHOR NAME:
NARSINGOJU SAI SOUJANYA
Project: Log File Analyzer Using C++ STL Containers  
Language: C++  
Category: C++ / STL / File Handling

Developed as part of Embedded Systems learning
