#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main() {
    ifstream inputFile("students.txt");
    if (!inputFile) {
        cerr << "Error: Could not open students.txt\n";
        return 1;
    }

    int targetRollNumber;
    cout << "Enter roll number to search: ";
    if (!(cin >> targetRollNumber)) {
        cerr << "Error: Invalid roll number\n";
        return 1;
    }

    string line;
    bool found = false;
    while (getline(inputFile, line)) {
        istringstream record(line);
        string rollText;
        string name;
        string marksText;
        int rollNumber;
        double marks;

        if (!getline(record, rollText, '|') ||
            !getline(record, name, '|') ||
            !getline(record, marksText)) {
            cerr << "Warning: Skipping malformed student record\n";
            continue;
        }

        istringstream rollInput(rollText);
        istringstream marksInput(marksText);
        if (!(rollInput >> rollNumber) || !(marksInput >> marks)) {
            cerr << "Warning: Skipping record with invalid numeric fields\n";
            continue;
        }

        if (rollNumber == targetRollNumber) {
            cout << "Record Found\n"
                 << "Roll Number: " << rollNumber << '\n'
                 << "Name: " << name << '\n'
                 << "Marks: " << marks << '\n';
            found = true;
            break;
        }
    }

    if (inputFile.bad()) {
        cerr << "Error: A file read error occurred\n";
        return 1;
    }
    if (!found) {
        cout << "Student record not found.\n";
    }
    return 0;
}
