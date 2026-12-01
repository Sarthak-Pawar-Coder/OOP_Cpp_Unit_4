#include <fstream>
#include <iostream>

using namespace std;

int main() {
    fstream file("navigation.txt", ios::in | ios::out | ios::trunc);
    if (!file) {
        cerr << "Error: Could not open navigation.txt\n";
        return 1;
    }

    file << "ABCDE";
    file.flush();
    if (!file) {
        cerr << "Error: Could not write navigation.txt\n";
        return 1;
    }
    cout << "Output position after writing: " << file.tellp() << '\n';

    file.seekg(0, ios::beg);
    char firstCharacter;
    if (!file.get(firstCharacter)) {
        cerr << "Error: Could not read first character\n";
        return 1;
    }
    cout << "First character: " << firstCharacter << '\n'
         << "Input position after reading one character: " << file.tellg() << '\n';

    file.seekg(2, ios::beg);
    char thirdCharacter;
    if (!file.get(thirdCharacter)) {
        cerr << "Error: Could not read character at position 2\n";
        return 1;
    }
    cout << "Character at position 2: " << thirdCharacter << '\n';

    file.clear();
    file.seekp(5, ios::beg);
    file.put('F');
    file.close();
    if (!file) {
        cerr << "Error: Could not finish writing navigation.txt\n";
        return 1;
    }

    cout << "Navigation completed. Check navigation.txt\n";
    return 0;
}
