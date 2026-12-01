#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

using namespace std;

class Book {
private:
    int bookId;
    string title;
    string author;
    bool issued;

public:
    Book(int id, const string& bookTitle, const string& bookAuthor, bool issueStatus = false)
        : bookId(id), title(bookTitle), author(bookAuthor), issued(issueStatus) {}

    int getBookId() const {
        return bookId;
    }

    string toFileRecord() const {
        return to_string(bookId) + "|" + title + "|" + author + "|" +
               (issued ? "1" : "0");
    }

    void display() const {
        cout << "Book ID: " << bookId << '\n'
             << "Title: " << title << '\n'
             << "Author: " << author << '\n'
             << "Status: " << (issued ? "Issued" : "Available") << '\n';
    }
};

const char* BOOK_FILE = "library_books.txt";

bool bookIdExists(int targetId) {
    ifstream inputFile(BOOK_FILE);
    if (!inputFile) {
        return false;
    }

    string line;
    while (getline(inputFile, line)) {
        istringstream record(line);
        string idText;
        int id;
        if (getline(record, idText, '|')) {
            istringstream idInput(idText);
            if ((idInput >> id) && id == targetId) {
                return true;
            }
        }
    }
    return false;
}

void addBook() {
    int id;
    string title;
    string author;

    cout << "Enter book ID: ";
    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Error: Invalid book ID\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (bookIdExists(id)) {
        cout << "A book with that ID already exists.\n";
        return;
    }
    cout << "Enter title: ";
    if (!getline(cin, title) || title.empty() || title.find('|') != string::npos) {
        cerr << "Error: Title must be non-empty and cannot contain '|'\n";
        return;
    }
    cout << "Enter author: ";
    if (!getline(cin, author) || author.empty() || author.find('|') != string::npos) {
        cerr << "Error: Author must be non-empty and cannot contain '|'\n";
        return;
    }

    Book book(id, title, author);
    ofstream outputFile(BOOK_FILE, ios::app);
    if (!outputFile) {
        cerr << "Error: Could not open " << BOOK_FILE << '\n';
        return;
    }
    outputFile << book.toFileRecord() << '\n';
    if (!outputFile) {
        cerr << "Error: Could not save the book record\n";
        return;
    }
    cout << "Book added successfully.\n";
}

void displayBooks() {
    ifstream inputFile(BOOK_FILE);
    if (!inputFile) {
        cout << "No library record file found.\n";
        return;
    }

    string line;
    bool anyBooks = false;
    while (getline(inputFile, line)) {
        istringstream record(line);
        string idText;
        string title;
        string author;
        string issuedText;
        int id;
        if (!getline(record, idText, '|') ||
            !getline(record, title, '|') ||
            !getline(record, author, '|') ||
            !getline(record, issuedText)) {
            cerr << "Warning: Skipping malformed book record\n";
            continue;
        }
        istringstream idInput(idText);
        if (!(idInput >> id) || (issuedText != "0" && issuedText != "1")) {
            cerr << "Warning: Skipping book record with invalid fields\n";
            continue;
        }

        Book book(id, title, author, issuedText == "1");
        book.display();
        cout << "-------------------------\n";
        anyBooks = true;
    }
    if (inputFile.bad()) {
        cerr << "Error: A file read error occurred\n";
    } else if (!anyBooks) {
        cout << "No books are stored yet.\n";
    }
}

void searchBook() {
    int targetId;
    cout << "Enter book ID to search: ";
    if (!(cin >> targetId)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Error: Invalid book ID\n";
        return;
    }

    ifstream inputFile(BOOK_FILE);
    if (!inputFile) {
        cout << "No library record file found.\n";
        return;
    }

    string line;
    while (getline(inputFile, line)) {
        istringstream record(line);
        string idText;
        string title;
        string author;
        string issuedText;
        int id;
        if (getline(record, idText, '|') &&
            getline(record, title, '|') &&
            getline(record, author, '|') &&
            getline(record, issuedText)) {
            istringstream idInput(idText);
            if ((idInput >> id) && id == targetId &&
                (issuedText == "0" || issuedText == "1")) {
                Book book(id, title, author, issuedText == "1");
                book.display();
                return;
            }
        }
    }
    if (inputFile.bad()) {
        cerr << "Error: A file read error occurred\n";
    } else {
        cout << "Book not found.\n";
    }
}

int main() {
    int choice = -1;
    do {
        cout << "\nLibrary Record System\n"
             << "1. Add Book\n"
             << "2. Display Books\n"
             << "3. Search Book by ID\n"
             << "0. Exit\n"
             << "Enter choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cerr << "Error: Enter a valid menu number\n";
            continue;
        }

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 0: cout << "Exiting program.\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
