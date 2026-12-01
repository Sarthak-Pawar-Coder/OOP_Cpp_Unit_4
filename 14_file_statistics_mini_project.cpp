#include <cctype>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

bool isVowel(char ch) {
    ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u';
}

int main() {
    string fileName;
    cout << "Enter file name: ";
    if (!getline(cin, fileName) || fileName.empty()) {
        cerr << "Error: Invalid file name\n";
        return 1;
    }

    ifstream inputFile(fileName, ios::binary);
    if (!inputFile) {
        cerr << "Error: Could not open " << fileName << '\n';
        return 1;
    }

    size_t lines = 0;
    size_t words = 0;
    size_t characters = 0;
    size_t vowels = 0;
    size_t digits = 0;
    size_t spaces = 0;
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
            if (ch == ' ') {
                ++spaces;
            }
            insideWord = false;
        } else if (!insideWord) {
            ++words;
            insideWord = true;
        }
        if (isalpha(static_cast<unsigned char>(ch)) && isVowel(ch)) {
            ++vowels;
        }
        if (isdigit(static_cast<unsigned char>(ch))) {
            ++digits;
        }
    }

    if (inputFile.bad()) {
        cerr << "Error: A file read error occurred\n";
        return 1;
    }
    if (characters > 0 && lastCharacter != '\n') {
        ++lines;
    }

    cout << "\nFile Statistics\n"
         << "Lines: " << lines << '\n'
         << "Words: " << words << '\n'
         << "Characters: " << characters << '\n'
         << "Vowels: " << vowels << '\n'
         << "Digits: " << digits << '\n'
         << "Spaces: " << spaces << '\n';
    return 0;
}
