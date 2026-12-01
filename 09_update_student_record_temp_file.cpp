#include <cstdio>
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
    double updatedMarks;
    cout << "Enter roll number to update: ";
    if (!(cin >> targetRollNumber)) {
        cerr << "Error: Invalid roll number\n";
        return 1;
    }
    cout << "Enter updated marks: ";
    if (!(cin >> updatedMarks)) {
        cerr << "Error: Invalid marks\n";
        return 1;
    }

    ofstream temporaryFile("students_temp.txt");
    if (!temporaryFile) {
        cerr << "Error: Could not create students_temp.txt\n";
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

        if (getline(record, rollText, '|') &&
            getline(record, name, '|') &&
            getline(record, marksText)) {
            istringstream rollInput(rollText);
            if (rollInput >> rollNumber && rollNumber == targetRollNumber) {
                temporaryFile << rollNumber << '|' << name << '|'
                              << updatedMarks << '\n';
                found = true;
                continue;
            }
        }
        temporaryFile << line << '\n';
    }

    inputFile.close();
    temporaryFile.close();
    if (inputFile.bad() || !temporaryFile) {
        cerr << "Error: Could not complete the record update\n";
        return 1;
    }
    if (!found) {
        if (std::remove("students_temp.txt") != 0) {
            cerr << "Error: Could not remove temporary file\n";
            return 1;
        }
        cout << "Student record not found. No update performed.\n";
        return 0;
    }

    if (std::remove("students.txt") != 0) {
        cerr << "Error: Could not remove old students.txt\n";
        return 1;
    }
    if (std::rename("students_temp.txt", "students.txt") != 0) {
        cerr << "Error: Could not rename temporary file\n";
        return 1;
    }

    cout << "Student marks updated successfully.\n";
    return 0;
}
