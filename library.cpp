#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Book class
class Book {
private:
    int bookID;
    string title;
    string author;
    bool isIssued;

public:
    Book(int id, string t, string a) {
        bookID = id;
        title = t;
        author = a;
        isIssued = false;
    }

    void issue() {
        if (isIssued) {
            cout << "The book is already issued!" << endl;
        } else {
            isIssued = true;
            cout << "Book has now been issued!" << endl;
        }
    }

    void returnBook() {
        if (!isIssued) {
            cout << "The book wasn't issued!" << endl;
        } else {
            isIssued = false;
            cout << "Book has been returned." << endl;
        }
    }

    void display() const {
        cout << "[" << bookID << "] " << title << " by " << author;
        cout << " - Status: " << (isIssued ? "Issued" : "Available") << endl;
    }

    int getID() const { return bookID; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool getStatus() const { return isIssued; }
};

// User class
class User {
private:
    int userID;
    string name;
    vector<int> issuedBooks;

public:
    User(int id, string username) {
        userID = id;
        name = username;
    }

    void display() const {
        cout << "User ID: " << userID << ", Username: " << name << endl;
        cout << "Borrowed Books: ";
        if (issuedBooks.empty()) {
            cout << "None!" << endl;
        } else {
            for (int id : issuedBooks)
                cout << id << " ";
            cout << endl;
        }
    }

    void borrowBook(int bookID) {
        if (find(issuedBooks.begin(), issuedBooks.end(), bookID) == issuedBooks.end()) {
            issuedBooks.push_back(bookID);
            cout << "Book ID " << bookID << " borrowed by " << name << endl;
        } else {
            cout << "Book ID " << bookID << " is already borrowed by " << name << endl;
        }
    }

    void returnBook(int bookID) {
        auto it = find(issuedBooks.begin(), issuedBooks.end(), bookID);
        if (it != issuedBooks.end()) {
            issuedBooks.erase(it);
            cout << "Book ID " << bookID << " returned by " << name << endl;
        } else {
            cout << "Book ID " << bookID << " not found in user's borrowed list." << endl;
        }
    }

    bool hasBook(int bookID) const {
        return find(issuedBooks.begin(), issuedBooks.end(), bookID) != issuedBooks.end();
    }

    int getID() const { return userID; }
    string getName() const { return name; }
};

// LibraryManager class
class LibraryManager {
private:
    vector<Book> books;
    vector<User> users;

public:
    void addBook() {
        string bookname, authorname;
        int bid;

        cin.ignore();
        cout << "Name of the book to be added: ";
        getline(cin, bookname);

        cout << "Enter the Book ID: ";
        cin >> bid;
        cin.ignore();

        cout << "Enter the name of the Author: ";
        getline(cin, authorname);

        Book newBook(bid, bookname, authorname);
        books.push_back(newBook);

        cout << "Book has been added to your system successfully!" << endl;
    }

    void issueBook() {
        int uid, bid;

        std::cout << "Enter the Usernames ID: ";
        cin >> uid;

        std::cout << "Enter the Books ID: ";
        cin >> bid;

        // Find the user
        User* userPtr = nullptr;
        for (User& u : users) {
            if (u.getID() == uid) {
                userPtr = &u;
                break;
            }
        }
        if (!userPtr) {
            std::cout << "user not found!" << std::endl;
            return;
        }

        //Find the book
            Book* bookPtr = nullptr;
    for (Book& b : books) {
        if (b.getID() == bid) {
            bookPtr = &b;
            break;
        }
    }

    if (!bookPtr) {
        cout << "❌ Book not found.\n";
        return;
    }

    // Check if the book is already issued
    if (bookPtr->getStatus()) {
        cout << "❌ Book is already issued.\n";
        return;
    }

    // Issue book
    bookPtr->issue();
    userPtr->borrowBook(bid);
}

    void addUser() {
        string username;
        int uid;

        cin.ignore();
        cout << "Enter your name: ";
        getline(cin, username);

        cout << "Please enter the User ID: ";
        cin >> uid;

        User newuser(uid, username);
        users.push_back(newuser);

        cout << "New user has been added successfully!" << endl;
    }

    void returnBook() {
        int uid, bid;
        cout << "Enter user ID: ";
        cin >> uid;
        cout << "Enter book ID to return: ";
        cin >> bid;

        for (User& u : users) {
            if (u.getID() == uid) {
                u.returnBook(bid);
                for (Book& b : books) {
                    if (b.getID() == bid) {
                        b.returnBook();
                        return;
                    }
                }
            }
        }

        cout << "User or Book not found." << endl;
    }

    void showAllBooks() {
        cout << "======= List of Books in the System =======" << endl;
        for (const Book& b : books) {
            b.display();
        }
    }

    void showAllUsers() {
        cout << "======= List of Users in the System =======" << endl;
        for (const User& u : users) {
            u.display();
        }
    }
};

// Main
int main() {
    LibraryManager lib;
    int choice;

    while (true) {
        cout << "\nEnter a number for the given options below:" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Add User" << endl;
        cout << "3. Issue Book" << endl;
        cout << "4. Return Book" << endl;
        cout << "5. View All Books" << endl;
        cout << "6. View All Users" << endl;
        cout << "7. Exit" << endl;

        cout << "Your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                lib.addBook();
                break;
            case 2:
                lib.addUser();
                break;
            case 3:
                lib.issueBook();
                break;
            case 4:
                lib.returnBook();
                break;
            case 5:
                lib.showAllBooks();
                break;
            case 6:
                lib.showAllUsers();
                break;
            case 7:
                cout << "Exiting program..." << endl;
                return 0;
            default:
                cout << "Invalid option. Try again!" << endl;
        }
    }
}
