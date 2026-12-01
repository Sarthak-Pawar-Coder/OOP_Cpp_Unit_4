#include <fstream>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

int main() {
    int rollNumber;
    string name;
    double marks;

    cout << "Enter roll number: ";
    if (!(cin >> rollNumber)) {
        cerr << "Error: Invalid roll number\n";
        return 1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter name: ";
    if (!getline(cin, name) || name.find('|') != string::npos) {
        cerr << "Error: Name is invalid or contains the record delimiter '|'\n";
        return 1;
    }

    cout << "Enter marks: ";
    if (!(cin >> marks)) {
        cerr << "Error: Invalid marks\n";
        return 1;
    }

    ofstream outputFile("students.txt", ios::app);
    if (!outputFile) {
        cerr << "Error: Could not open students.txt\n";
        return 1;
    }

    outputFile << rollNumber << '|' << name << '|' << marks << '\n';
    outputFile.close();
    if (!outputFile) {
        cerr << "Error: Could not save the student record\n";
        return 1;
    }

    cout << "Student record saved successfully.\n";
    return 0;
}
