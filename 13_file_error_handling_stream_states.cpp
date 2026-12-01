#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main() {
    string fileName;
    ifstream inputFile;

    while (!inputFile.is_open()) {
        cout << "Enter file name to read: ";
        if (!getline(cin, fileName)) {
            cerr << "Error: No file name was provided\n";
            return 1;
        }
        inputFile.open(fileName);
        if (!inputFile.is_open()) {
            cerr << "Could not open " << fileName << ". Try again.\n";
            inputFile.clear();
        }
    }

    string line;
    while (getline(inputFile, line)) {
        cout << line << '\n';
    }

    if (inputFile.bad()) {
        cerr << "A serious file I/O error occurred.\n";
        return 1;
    }
    if (inputFile.eof()) {
        cout << "End of file reached normally.\n";
    } else if (inputFile.fail()) {
        cerr << "A logical file read error occurred.\n";
        return 1;
    }
    return 0;
}
