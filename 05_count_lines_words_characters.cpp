#include <cctype>
#include <fstream>
#include <iostream>

using namespace std;

int main() {
    ifstream inputFile("message.txt", ios::binary);
    if (!inputFile) {
        cerr << "Error: Could not open message.txt\n";
        return 1;
    }

    size_t lines = 0;
    size_t words = 0;
    size_t characters = 0;
    bool insideWord = false;
    char ch = '\0';
    char lastCharacter = '\0';

    while (inputFile.get(ch)) {
        ++characters;
        lastCharacter = ch;
        if (ch == '\n') {
            ++lines;
        }
        if (isspace(static_cast<unsigned char>(ch))) {
            insideWord = false;
        } else if (!insideWord) {
            ++words;
            insideWord = true;
        }
    }

    if (inputFile.bad()) {
        cerr << "Error: A file read error occurred\n";
        return 1;
    }
    if (characters > 0 && lastCharacter != '\n') {
        ++lines;
    }

    cout << "Lines: " << lines << '\n'
         << "Words: " << words << '\n'
         << "Characters: " << characters << '\n';
    return 0;
}
