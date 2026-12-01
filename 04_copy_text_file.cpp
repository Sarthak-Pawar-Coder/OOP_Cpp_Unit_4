#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main() {
    ifstream sourceFile("message.txt", ios::binary);
    if (!sourceFile) {
        cerr << "Error: Could not open message.txt\n";
        return 1;
    }

    ofstream destinationFile("message_copy.txt", ios::binary);
    if (!destinationFile) {
        cerr << "Error: Could not create message_copy.txt\n";
        return 1;
    }

    destinationFile << sourceFile.rdbuf();
    if (sourceFile.bad() || !destinationFile) {
        cerr << "Error: File copy failed\n";
        return 1;
    }

    cout << "File copied successfully to message_copy.txt\n";
    return 0;
}
