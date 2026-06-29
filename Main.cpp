#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    bool issued;
};

vector<Book> loadBooks() {
    vector<Book> books;
    ifstream file("library.txt");

    Book b;

    while (file >> b.id) {
        file.ignore();
        getline(file, b.title);
        getline(file, b.author);
        file >> b.issued;
        file.ignore();

        books.push_back(b);
    }

    file.close();
    return books;
}

void saveBooks(vector<Book> books) {
    ofstream file("library.txt");

    for (Book b : books) {
        file << b.id << endl;
        file << b.title << endl;
        file << b.author << endl;
        file << b.issued << endl;
    }

    file.close();
}

void addBook() {
    vector<Book> books = loadBooks();

    Book b;

    cout << "\nEnter Book ID: ";
    cin >> b.id;
    cin.ignore();

    cout << "Enter Title: ";
    getline(cin, b.title);

    cout << "Enter Author: ";
    getline(cin, b.author);

    b.issued = false;

    books.push_back(b);

    saveBooks(books);

    cout << "\nBook Added Successfully!\n";
}

void displayBooks() {
    vector<Book> books = loadBooks();

    if (books.empty()) {
        cout << "\nNo Books Available.\n";
        return;
    }

    cout << "\n===== Library Books =====\n";

    for (Book b : books) {
        cout << "\nBook ID : " << b.id;
        cout << "\nTitle   : " << b.title;
        cout << "\nAuthor  : " << b.author;
        cout << "\nStatus  : " << (b.issued ? "Issued" : "Available") << endl;
    }
}

void issueBook() {
    vector<Book> books = loadBooks();

    int id;

    cout << "\nEnter Book ID: ";
    cin >> id;

    bool found = false;

    for (Book &b : books) {
        if (b.id == id) {
            found = true;

            if (!b.issued) {
                b.issued = true;
                cout << "\nBook Issued Successfully!\n";
            } else {
                cout << "\nBook Already Issued.\n";
            }
        }
    }

    saveBooks(books);

    if (!found)
        cout << "\nBook Not Found.\n";
}

void returnBook() {
    vector<Book> books = loadBooks();

    int id;

    cout << "\nEnter Book ID: ";
    cin >> id;

    bool found = false;

    for (Book &b : books) {
        if (b.id == id) {
            found = true;

            if (b.issued) {
                b.issued = false;
                cout << "\nBook Returned Successfully!\n";
            } else {
                cout << "\nBook Was Not Issued.\n";
            }
        }
    }

    saveBooks(books);

    if (!found)
        cout << "\nBook Not Found.\n";
}

void searchBook() {
    vector<Book> books = loadBooks();

    cin.ignore();

    string keyword;

    cout << "\nEnter Title or Author: ";
    getline(cin, keyword);

    bool found = false;

    for (Book b : books) {
        if (b.title.find(keyword) != string::npos ||
            b.author.find(keyword) != string::npos) {

            found = true;

            cout << "\nBook ID : " << b.id;
            cout << "\nTitle   : " << b.title;
            cout << "\nAuthor  : " << b.author;
            cout << "\nStatus  : " << (b.issued ? "Issued" : "Available") << endl;
        }
    }

    if (!found)
        cout << "\nNo Matching Book Found.\n";
}

int main() {

    int choice;

    do {

        cout << "\n========== LIBRARY MANAGEMENT ==========\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Search Book\n";
        cout << "6. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            addBook();
            break;

        case 2:
            displayBooks();
            break;

        case 3:
            issueBook();
            break;

        case 4:
            returnBook();
            break;

        case 5:
            searchBook();
            break;

        case 6:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}