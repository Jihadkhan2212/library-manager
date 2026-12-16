#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Book {
    int id;
    string title;
    string author;
    bool isAvailable;
};

vector<Book> library;

void addBook() {
    Book b;
    cout << "Enter Book ID: ";
    cin >> b.id;
    cin.ignore();
    cout << "Enter Title: ";
    getline(cin, b.title);
    cout << "Enter Author: ";
    getline(cin, b.author);
    b.isAvailable = true;
    library.push_back(b);
    cout << "Book added successfully!\n";
}

void displayBooks() {
    if (library.empty()) {
        cout << "No books in library.\n";
        return;
    }
    for (const auto& b : library) {
        cout << "ID: " << b.id << " | Title: " << b.title 
             << " | Author: " << b.author 
             << " | Status: " << (b.isAvailable ? "Available" : "Issued") << "\n";
    }
}

void searchBook() {
    int searchId;
    cout << "Enter Book ID to search: ";
    cin >> searchId;
    for (const auto& b : library) {
        if (b.id == searchId) {
            cout << "Found -> Title: " << b.title << " by " << b.author 
                 << " (" << (b.isAvailable ? "Available" : "Issued") << ")\n";
            return;
        }
    }
    cout << "Book not found.\n";
}

void issueBook() {
    int id;
    cout << "Enter Book ID to issue: ";
    cin >> id;
    for (auto& b : library) {
        if (b.id == id) {
            if (b.isAvailable) {
                b.isAvailable = false;
                cout << "Book issued successfully.\n";
            } else {
                cout << "Book is already issued.\n";
            }
            return;
        }
    }
    cout << "Book not found.\n";
}

void returnBook() {
    int id;
    cout << "Enter Book ID to return: ";
    cin >> id;
    for (auto& b : library) {
        if (b.id == id) {
            if (!b.isAvailable) {
                b.isAvailable = true;
                cout << "Book returned successfully.\n";
            } else {
                cout << "Book was not issued.\n";
            }
            return;
        }
    }
    cout << "Book not found.\n";
}

int main() {
    int choice;
    while (true) {
        cout << "\n=== Library Manager ===\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book by ID\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        if (choice == 1) addBook();
        else if (choice == 2) displayBooks();
        else if (choice == 3) searchBook();
        else if (choice == 4) issueBook();
        else if (choice == 5) returnBook();
        else if (choice == 0) break;
        else cout << "Invalid choice!\n";
    }
    return 0;
}
