#include "LogAnalyzer.h"
#include <limits>
#include <cctype>
#include <cstdlib>

bool isValidTimestamp(string timestamp);
bool isValidIP(string ip)
{
    stringstream ss(ip);
    string part;
    int count = 0;

    while (getline(ss, part, '.'))
    {
        if (part.empty())
            return false;

        for (char ch : part)
        {
            if (!isdigit(static_cast<unsigned char>(ch)))
                return false;
        }

        int num = stoi(part);

        if (num < 0 || num > 255)
            return false;

        count++;
    }

    return count == 4;
}
bool LogAnalyzer::readLogFile()
{
    ifstream file("logfile.txt");

    if (!file.is_open())
    {
        cout << "Error: Unable to open logfile.txt" << endl;
        return false;
    }
        logs.clear();
        levelCount.clear();
        ipCount.clear();
        timeLogs.clear();
     string line;
     bool hasLine = false;
     bool loadedAny = false;
    while (getline(file, line))
    {
        hasLine = true;
          // Ignore blank or whitespace-only lines
        if (line.find_first_not_of(" \t\r\n") == string::npos)
        continue;
        stringstream ss(line);

        LogEntry entry;

        ss >> entry.timestamp;

        string time;
        ss >> time;

        entry.timestamp += " " + time;

        if (!(ss >> entry.logLevel >> entry.ipAddress))
        {
            cout << "Skipping malformed log entry: " << line << endl;
            continue;
        }
        if (entry.logLevel != "INFO" &&entry.logLevel != "WARN" &&entry.logLevel != "ERROR")
        {
              cout << "Skipping invalid log level: "
             << entry.logLevel << endl;

        continue;
        }
        if (!isValidIP(entry.ipAddress))
        {
            cout << "Skipping invalid IP address: "
                << entry.ipAddress << endl;
            continue;
        }
        getline(ss, entry.message);

        if (entry.message.empty() || entry.message.find_first_not_of(' ') == string::npos)
        {
         cout << "Skipping malformed log entry: " << line << endl;
         continue;
        }
        if (!entry.message.empty() && entry.message[0] == ' ')
        {
            entry.message.erase(0, 1);
        }
        if (!isValidTimestamp(entry.timestamp))
        {
            cout << "Skipping invalid timestamp: "
                 << entry.timestamp << endl;

             continue;
        }
        logs.push_back(entry);

        levelCount[entry.logLevel]++;

        ipCount[entry.ipAddress]++;

        timeLogs.insert({entry.timestamp, entry});
        loadedAny = true;
    }

   file.close();

    if (!hasLine)
    {
    cout << "Log file is empty!" << endl;
    }
    else if (!loadedAny)
    {
    cout << "No valid log entries found!" << endl;
    }
    else
    {
    cout << "Log file loaded successfully!" << endl;
    } 
    return loadedAny;
}
void LogAnalyzer::displayTotalLogs()
{
    cout << "\nTotal Logs: " << logs.size() << endl;
}
void LogAnalyzer::analyzeLogLevels()
{
    cout << "\nLog Level Frequency:\n";

    for (auto it = levelCount.begin(); it != levelCount.end(); it++)
    {
        cout << it->first << " : " << it->second << endl;
    }
}
void LogAnalyzer::findTopIPs()
{
    // Create a vector of pairs
    vector<pair<string, int>> ipList;

    // Copy unordered_map elements into vector
    for (auto it = ipCount.begin(); it != ipCount.end(); it++)
    {
        ipList.push_back(*it);
    }

    // Sort based on request count
    sort(ipList.begin(), ipList.end(),
         [](pair<string, int> a, pair<string, int> b)
         {
             if (a.second == b.second)
                 return a.first < b.first;

             return a.second > b.second;
         });

    cout << "\nTop 3 IP Addresses:\n";

    int count = 0;

    for (auto it = ipList.begin(); it != ipList.end() && count < 3; it++)
    {
        cout << it->first << " -> "
             << it->second << " requests" << endl;

        count++;
    }
}
void LogAnalyzer::displayErrorLogs()
{
    cout << "\nError Logs:\n";

    for (auto it = logs.begin(); it != logs.end(); it++)
    {
        if (it->logLevel == "ERROR")
        {
            cout << it->timestamp << " "
                 << it->logLevel << " "
                 << it->ipAddress << " "
                 << it->message << endl;
        }
    }
}
bool isValidTimestamp(string timestamp)
{
    if (timestamp.length() != 19)
        return false;

    if (timestamp[4] != '-' || timestamp[7] != '-' ||
        timestamp[10] != ' ' || timestamp[13] != ':' ||
        timestamp[16] != ':')
        return false;

    for (int i = 0; i < 19; i++)
    {
        if (i == 4 || i == 7 || i == 10 ||
            i == 13 || i == 16)
            continue;

        if (!isdigit(static_cast<unsigned char>(timestamp[i])))
            return false;
    }

    int year = stoi(timestamp.substr(0, 4));
    int month = stoi(timestamp.substr(5, 2));
    int day = stoi(timestamp.substr(8, 2));
    int hour = stoi(timestamp.substr(11, 2));
    int minute = stoi(timestamp.substr(14, 2));
    int second = stoi(timestamp.substr(17, 2));

    if (year < 1 || month < 1 || month > 12 ||
        hour > 23 || minute > 59 || second > 59)
        return false;

    int daysInMonth[] =
    {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    // Leap year calculation
    if ((year % 400 == 0) ||
        (year % 4 == 0 && year % 100 != 0))
    {
        daysInMonth[1] = 29;
    }

    if (day < 1 || day > daysInMonth[month - 1])
        return false;

    return true;
}
void LogAnalyzer::requestsPerTimeWindow()
{
    string startTime, endTime;

    cout << "\nEnter start timestamp (YYYY-MM-DD HH:MM:SS): ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, startTime);

    cout << "Enter end timestamp (YYYY-MM-DD HH:MM:SS): ";
    getline(cin, endTime);
    if (!isValidTimestamp(startTime) ||
    !isValidTimestamp(endTime))
    {
        cout << "Invalid timestamp!" << endl;
        return;
    }

    if (startTime > endTime)
    {
        cout << "Invalid time interval!" << endl;
        return;
    }

    int count = 0;

    for (auto it = timeLogs.begin(); it != timeLogs.end(); it++)
    {
        if (it->first >= startTime && it->first <= endTime)
        {
            count++;
        }
    }

    cout << "\nTotal requests in the specified time window: "
         << count << endl;
}

void LogAnalyzer::searchKeyword()
{
    string keyword;

    cout << "\nEnter keyword to search: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, keyword);

    // Check for empty or whitespace-only input
    if (keyword.find_first_not_of(" \t\r\n") == string::npos)
    {
        cout << "Search keyword cannot be empty!" << endl;
        return;
    }

    // Convert keyword to lowercase
    transform(keyword.begin(), keyword.end(), keyword.begin(),
        [](unsigned char ch)
        {
            return tolower(ch);
        });

    bool found = false;

    for (auto it = logs.begin(); it != logs.end(); it++)
    {
        // Combine all log fields
        string completeLog = it->timestamp + " " +
                             it->logLevel + " " +
                             it->ipAddress + " " +
                             it->message;

        // Convert complete log to lowercase
        transform(completeLog.begin(), completeLog.end(),
                  completeLog.begin(),
            [](unsigned char ch)
            {
                return tolower(ch);
            });

        // Search keyword across all fields
        if (completeLog.find(keyword) != string::npos)
        {
            cout << it->timestamp << " "
                 << it->logLevel << " "
                 << it->ipAddress << " "
                 << it->message << endl;

            found = true;
        }
    }

    if (!found)
    {
        cout << "No matching logs found." << endl;
    }
}