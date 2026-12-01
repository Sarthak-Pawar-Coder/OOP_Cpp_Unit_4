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

    string searchWord;
    cout << "Enter word to search: ";
    if (!(cin >> searchWord) || searchWord.empty()) {
        cerr << "Error: Invalid search word\n";
        return 1;
    }

    string word;
    size_t count = 0;
    while (inputFile >> word) {
        if (word == searchWord) {
            ++count;
        }
    }
    if (inputFile.bad()) {
        cerr << "Error: A file read error occurred\n";
        return 1;
    }

    cout << "The word '" << searchWord << "' occurred "
         << count << " time(s).\n";
    return 0;
}
