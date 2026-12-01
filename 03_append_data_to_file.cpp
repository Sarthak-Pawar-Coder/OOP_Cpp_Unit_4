#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main() {
    string text;
    cout << "Enter a line to append: ";
    if (!getline(cin, text)) {
        cerr << "Error: Could not read input\n";
        return 1;
    }

    ofstream outputFile("message.txt", ios::app);
    if (!outputFile) {
        cerr << "Error: Could not open message.txt for appending\n";
        return 1;
    }

    outputFile << text << '\n';
    outputFile.close();
    if (!outputFile) {
        cerr << "Error: Could not finish writing message.txt\n";
        return 1;
    }

    cout << "New line appended successfully.\n";
    return 0;
}
