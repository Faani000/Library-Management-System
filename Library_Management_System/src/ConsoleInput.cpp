#include "LmsModules.h"
#include <iostream>
#include <limits>

using namespace std;

int lmsReadInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) return -1;
        cout << "Invalid input. Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string lmsReadLine(const string& prompt, bool allowEmpty) {
    string value;
    while (true) {
        cout << prompt;
        if (!getline(cin, value)) return "";
        if (allowEmpty || !value.empty()) return value;
        cout << "This field cannot be empty.\n";
    }
}
