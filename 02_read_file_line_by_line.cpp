#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main() {
    ifstream inputFile("message.txt");
    if (!inputFile) {
        cerr << "Error: Could not open message.txt\n";
        return 1;
    }

    string line;
    size_t lineNumber = 1;
    while (getline(inputFile, line)) {
        cout << lineNumber++ << ": " << line << '\n';
    }

    if (inputFile.bad()) {
        cerr << "Error: A file read error occurred\n";
        return 1;
    }
    return 0;
}
