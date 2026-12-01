#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

using namespace std;

const char* RECORD_FILE = "student_records.txt";
const char* TEMP_FILE = "student_records_temp.txt";

bool parseRecord(const string& line, int& rollNumber, string& name, double& marks) {
    istringstream record(line);
    string rollText;
    string marksText;
    if (!getline(record, rollText, '|') ||
        !getline(record, name, '|') ||
        !getline(record, marksText)) {
        return false;
    }

    istringstream rollInput(rollText);
    istringstream marksInput(marksText);
    return static_cast<bool>(rollInput >> rollNumber) &&
           static_cast<bool>(marksInput >> marks);
}

bool findStudent(int targetRoll, int& foundRoll, string& foundName, double& foundMarks) {
    ifstream inputFile(RECORD_FILE);
    if (!inputFile) {
        return false;
    }

    string line;
    while (getline(inputFile, line)) {
        int rollNumber;
        string name;
        double marks;
        if (parseRecord(line, rollNumber, name, marks) && rollNumber == targetRoll) {
            foundRoll = rollNumber;
            foundName = name;
            foundMarks = marks;
            return true;
        }
    }
    return false;
}

void addStudent() {
    int rollNumber;
    string name;
    double marks;

    cout << "Enter roll number: ";
    if (!(cin >> rollNumber)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Error: Invalid roll number\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    int existingRoll;
    string existingName;
    double existingMarks;
    if (findStudent(rollNumber, existingRoll, existingName, existingMarks)) {
        cout << "A student with that roll number already exists.\n";
        return;
    }

    cout << "Enter name: ";
    if (!getline(cin, name) || name.empty() || name.find('|') != string::npos) {
        cerr << "Error: Name must be non-empty and cannot contain '|'\n";
        return;
    }
    cout << "Enter marks (0-100): ";
    if (!(cin >> marks) || marks < 0 || marks > 100) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Error: Marks must be a number from 0 to 100\n";
        return;
    }

    ofstream outputFile(RECORD_FILE, ios::app);
    if (!outputFile) {
        cerr << "Error: Could not open " << RECORD_FILE << '\n';
        return;
    }
    outputFile << rollNumber << '|' << name << '|' << marks << '\n';
    if (!outputFile) {
        cerr << "Error: Could not save the student record\n";
        return;
    }
    cout << "Record added successfully.\n";
}

void displayStudents() {
    ifstream inputFile(RECORD_FILE);
    if (!inputFile) {
        cout << "No student record file found.\n";
        return;
    }

    cout << "\n" << left << setw(15) << "Roll Number"
         << setw(28) << "Name" << "Marks\n"
         << "-------------------------------------------------------\n";
    string line;
    while (getline(inputFile, line)) {
        int rollNumber;
        string name;
        double marks;
        if (parseRecord(line, rollNumber, name, marks)) {
            cout << left << setw(15) << rollNumber
                 << setw(28) << name << fixed << setprecision(2) << marks << '\n';
        } else {
            cerr << "Warning: Skipping malformed student record\n";
        }
    }
    if (inputFile.bad()) {
        cerr << "Error: A file read error occurred\n";
    }
}

void searchStudent() {
    int targetRoll;
    cout << "Enter roll number to search: ";
    if (!(cin >> targetRoll)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Error: Invalid roll number\n";
        return;
    }

    int rollNumber;
    string name;
    double marks;
    if (findStudent(targetRoll, rollNumber, name, marks)) {
        cout << "Record Found\n"
             << "Roll Number: " << rollNumber << '\n'
             << "Name: " << name << '\n'
             << "Marks: " << marks << '\n';
    } else {
        cout << "Student not found.\n";
    }
}

void updateMarks() {
    ifstream inputFile(RECORD_FILE);
    if (!inputFile) {
        cout << "No student record file found.\n";
        return;
    }

    int targetRoll;
    double newMarks;
    cout << "Enter roll number to update: ";
    if (!(cin >> targetRoll)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Error: Invalid roll number\n";
        return;
    }
    cout << "Enter new marks (0-100): ";
    if (!(cin >> newMarks) || newMarks < 0 || newMarks > 100) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Error: Marks must be a number from 0 to 100\n";
        return;
    }

    ofstream temporaryFile(TEMP_FILE, ios::trunc);
    if (!temporaryFile) {
        cerr << "Error: Could not create temporary file\n";
        return;
    }

    string line;
    bool found = false;
    while (getline(inputFile, line)) {
        int rollNumber;
        string name;
        double marks;
        if (parseRecord(line, rollNumber, name, marks) && rollNumber == targetRoll) {
            temporaryFile << rollNumber << '|' << name << '|' << newMarks << '\n';
            found = true;
        } else {
            temporaryFile << line << '\n';
        }
    }
    inputFile.close();
    temporaryFile.close();
    if (inputFile.bad() || !temporaryFile) {
        cerr << "Error: Could not complete temporary record file\n";
        return;
    }

    if (!found) {
        if (remove(TEMP_FILE) != 0) {
            cerr << "Error: Could not remove temporary file\n";
            return;
        }
        cout << "Student not found. No changes made.\n";
        return;
    }

    if (remove(RECORD_FILE) != 0) {
        cerr << "Error: Could not remove old record file\n";
        return;
    }
    if (rename(TEMP_FILE, RECORD_FILE) != 0) {
        cerr << "Error: Could not replace the record file\n";
        return;
    }
    cout << "Marks updated successfully.\n";
}

int main() {
    int choice = -1;
    do {
        cout << "\nStudent Record Manager\n"
             << "1. Add Student\n"
             << "2. Display All Students\n"
             << "3. Search Student\n"
             << "4. Update Marks\n"
             << "0. Exit\n"
             << "Enter choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cerr << "Error: Enter a valid menu number\n";
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateMarks(); break;
            case 0: cout << "Exiting program.\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
