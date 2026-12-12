#include "Utils.h"
#include <iostream>
#include <sstream>
#include <cstdlib>
using namespace std;

// If input ends (for example Ctrl+Z / Ctrl+D) we stop the program cleanly.
static string getLineOrExit() {
    string line;
    if (!getline(cin, line)) {
        cout << "\nInput ended. Exiting program." << endl;
        exit(0);
    }
    return line;
}

int readInt(const string& prompt, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        string line = getLineOrExit();
        stringstream ss(line);
        int value;
        char extra;
        // valid only if we read a number and nothing else after it
        if (ss >> value && !(ss >> extra)) {
            if (value >= minVal && value <= maxVal)
                return value;
        }
        cout << "  Invalid input. Enter a number from " << minVal
             << " to " << maxVal << "." << endl;
    }
}

string readText(const string& prompt) {
    while (true) {
        cout << prompt;
        string line = getLineOrExit();
        // remove spaces at the start and end
        size_t start = line.find_first_not_of(" \t\r");
        size_t end = line.find_last_not_of(" \t\r");
        if (start == string::npos) {
            cout << "  This field cannot be empty." << endl;
            continue;
        }
        line = line.substr(start, end - start + 1);
        if (line.find('|') != string::npos) {
            cout << "  The '|' character is not allowed." << endl;
            continue;
        }
        return line;
    }
}

void pressEnter() {
    cout << "\nPress Enter to continue...";
    getLineOrExit();
}

int splitLine(const string& line, string parts[], int maxParts) {
    int count = 0;
    string current = "";
    for (size_t i = 0; i < line.length(); i++) {
        if (line[i] == '|') {
            if (count < maxParts) parts[count] = current;
            count++;
            current = "";
        } else if (line[i] != '\r') {
            current += line[i];
        }
    }
    if (count < maxParts) parts[count] = current;
    count++;
    return count;
}
