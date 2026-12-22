#ifndef LOGENTRY_H
#define LOGENTRY_H

#include <iostream> 
#include <string>
using namespace std;

struct LogEntry
{
    string timestamp;
    string logLevel;
    string ipAddress;
    string message;
};

#endif