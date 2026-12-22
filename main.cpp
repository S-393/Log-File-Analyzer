#include <iostream>
#include "LogAnalyzer.h"
#include <limits>

using namespace std;

int main()
{
    LogAnalyzer analyzer;

    if(!analyzer.readLogFile())
    {
        return 1;
    }

    int choice;

    do
    {
        cout << "\n========== LOG FILE ANALYZER ==========\n";
        cout << "1. Display Total Logs\n";
        cout << "2. Analyze Log Level Frequency\n";
        cout << "3. Find Top 3 IP Addresses\n";
        cout << "4. Display Error Logs\n";
        cout << "5. Search Keyword\n";
        cout << "6. Requests Per Time Window\n";
        cout << "7. Exit\n";

        cout << "\nEnter your choice: ";
        if(!(cin >> choice))
        {
            cout<<"invalid input! Please enter a number."<<endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                analyzer.displayTotalLogs();
                break;

            case 2:
                analyzer.analyzeLogLevels();
                break;

            case 3:
                analyzer.findTopIPs();
                break;

            case 4:
                analyzer.displayErrorLogs();
                break;

            case 5:
                analyzer.searchKeyword();
                break;

            case 6:
                analyzer.requestsPerTimeWindow();
                break;

            case 7:
                cout << "Exiting Log File Analyzer..." << endl;
                break;

            default:
                cout << "Invalid choice! Try again." << endl;
        }

    } while (choice != 7);

    return 0;
}