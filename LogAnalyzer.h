#ifndef LOGANALYZER_H
#define LOGANALYZER_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <algorithm>

#include "LogEntry.h"

using namespace std;

class LogAnalyzer
{
private:

    // Stores all log entries
    vector<LogEntry> logs;

    // Stores frequency of log levels
    map<string, int> levelCount;

    // Stores request count for each IP
    unordered_map<string, int> ipCount;

    // Stores log entries based on timestamps
    multimap<string, LogEntry> timeLogs;


public:

    // Function declarations

    bool readLogFile();

    void displayTotalLogs();

    void analyzeLogLevels();

    void findTopIPs();

    void displayErrorLogs();

    void searchKeyword();

    void requestsPerTimeWindow();

};

#endif