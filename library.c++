// library.cpp
// Online Library Management System - Single File Implementation
// C++ OOP Assignment
// Compile:  g++ -std=c++11 library.cpp -o library
// Run app:  ./library
// Run tests: ./library --test

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <stdexcept>
#include <limits>
#include <cassert>

using namespace std;

// ──────────────────────────────────────────────
// Book Class
// ──────────────────────────────────────────────
class Book {
private:
    string isbn;
    string title;
    string author;
    int year;
    bool available = true;

public:
    Book(string isbn, string title, string author, int year)
        : isbn(std::move(isbn)), title(std::move(title)),
          author(std::move(author)), year(year) {}

    string getISBN()    const { return isbn; }
    string getTitle()   const { return title; }
    string getAuthor()  const { return author; }
    int    getYear()    const { return year; }
    bool   isAvailable() const { return available; }

    void borrow() {
        if (!available) throw runtime_error("Book is already borrowed.");
        available = false;
    }

    void returnBook() {
        if (available) throw runtime_error("Book is not borrowed.");
        available = true;
    }

    void display() const {
        cout << "ISBN: " << isbn << " | " << title << " by " << author
             << " (" << year << ") | " << (available ? "Available" : "Borrowed") << '\n';
    }
};

// ──────────────────────────────────────────────
// User Class
// ──────────────────────────────────────────────
class User {
private:
    string username;
    string password;                // Note: In real applications → use hashing!
    vector<string> borrowedISBNs;

public:
    User(string username, string password)
        : username(std::move(username)), password(std::move(password)) {}

    string getUsername() const { return username; }

    bool verifyPassword(const string& pwd) const { return password == pwd; }

    bool hasBorrowed(const string& isbn) const {
        return find(borrowedISBNs.begin(), borrowedISBNs.end(), isbn) != borrowedISBNs.end();
    }

    void borrow(const string& isbn) { borrowedISBNs.push_back(isbn); }

    void returnBook(const string& isbn) {
        auto it = find(borrowedISBNs.begin(), borrowedISBNs.end(), isbn);
        if (it == borrowedISBNs.end())
            throw runtime_error("This book was not borrowed by the user.");
        borrowedISBNs.erase(it);
    }

    void displayBorrowed() const {
        if (borrowedISBNs.empty()) {
            cout << "No books currently borrowed.\n";
            return;
        }
        cout << "Borrowed books (ISBNs):\n";
        for (const auto& isbn : borrowedISBNs)
            cout << "  - " << isbn << '\n';
    }
};

// ──────────────────────────────────────────────
// Library Class
// ──────────────────────────────────────────────
class Library {
private:
    vector<Book> books;
    map<string, User> users;

    Book* findBook(const string& isbn) {
        auto it = find_if(books.begin(), books.end(),
            [&](const Book& b) { return b.getISBN() == isbn; });
        return (it != books.end()) ? &(*it) : nullptr;
    }

public:
    void addBook(Book book) {
        books.push_back(std::move(book));
        cout << "Book added successfully.\n";
    }

    void removeBook(const string& isbn) {
        auto it = find_if(books.begin(), books.end(),
            [&](const Book& b) { return b.getISBN() == isbn; });
        if (it != books.end()) {
            books.erase(it);
            cout << "Book removed.\n";
        } else {
            cout << "Book not found.\n";
        }
    }

    vector<Book*> searchByTitle(const string& query) {
        vector<Book*> results;
        for (auto& book : books)
            if (book.getTitle().find(query) != string::npos)
                results.push_back(&book);
        return results;
    }

    vector<Book*> searchByAuthor(const string& query) {
        vector<Book*> results;
        for (auto& book : books)
            if (book.getAuthor().find(query) != string::npos)
                results.push_back(&book);
        return results;
    }

    void displayAllBooks() const {
        if (books.empty()) {
            cout << "No books in the library.\n";
            return;
        }
        for (const auto& book : books) book.display();
    }

    bool registerUser(const string& username, const string& password) {
        if (users.count(username)) {
            cout << "Username already exists.\n";
            return false;
        }
        users.emplace(username, User(username, password));
        cout << "User registered successfully.\n";
        return true;
    }

    User* login(const string& username, const string& password) {
        auto it = users.find(username);
        if (it != users.end() && it->second.verifyPassword(password)) {
            cout << "Login successful. Welcome, " << username << "!\n";
            return &it->second;
        }
        cout << "Invalid username or password.\n";
        return nullptr;
    }

    bool borrowBook(User& user, const string& isbn) {
        Book* book = findBook(isbn);
        if (!book) {
            cout << "Book not found.\n";
            return false;
        }
        if (!book->isAvailable()) {
            cout << "Book is already borrowed.\n";
            return false;
        }
        try {
            book->borrow();
            user.borrow(isbn);
            cout << "Book borrowed successfully.\n";
            return true;
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
            return false;
        }
    }

    bool returnBook(User& user, const string& isbn) {
        Book* book = findBook(isbn);
        if (!book) {
            cout << "Book not found.\n";
            return false;
        }
        if (book->isAvailable()) {
            cout << "This book was not borrowed.\n";
            return false;
        }
        if (!user.hasBorrowed(isbn)) {
            cout << "You did not borrow this book.\n";
            return false;
        }
        try {
            book->returnBook();
            user.returnBook(isbn);
            cout << "Book returned successfully.\n";
            return true;
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
            return false;
        }
    }
};

// ──────────────────────────────────────────────
// Test Suite
// ──────────────────────────────────────────────
#define TEST(name) cout << "TEST: " << name << " ... "
#define PASS() cout << "PASS\n"
#define FAIL(msg) cout << "FAIL → " << msg << "\n"

void runAllTests() {
    cout << "\n=== Running Library Management System Tests ===\n\n";
    int passed = 0, total = 0;

    Library lib;
    lib.addBook({"B001", "Clean Code", "Robert C. Martin", 2008});
    lib.addBook({"B002", "Design Patterns", "Erich Gamma", 1994});

    // Book tests
    TEST("Book borrow + return cycle"); total++;
    Book testBook("B999", "Test Book", "Tester", 2025);
    testBook.borrow();
    if (!testBook.isAvailable()) {
        testBook.returnBook();
        if (testBook.isAvailable()) { passed++; PASS(); }
        else FAIL("returnBook failed");
    } else FAIL("borrow failed");

    // User tests
    TEST("User borrow & return tracking"); total++;
    User user("testuser", "1234");
    user.borrow("B001");
    if (user.hasBorrowed("B001")) {
        user.returnBook("B001");
        if (!user.hasBorrowed("B001")) { passed++; PASS(); }
        else FAIL("return tracking failed");
    } else FAIL("borrow tracking failed");

    // Library tests
    TEST("Register user + login"); total++;
    lib.registerUser("alice", "secret");
    User* alice = lib.login("alice", "secret");
    if (alice && alice->getUsername() == "alice") { passed++; PASS(); }
    else FAIL("registration/login failed");

    TEST("Borrow + return integration"); total++;
    if (alice && lib.borrowBook(*alice, "B001") &&
        lib.returnBook(*alice, "B001")) { passed++; PASS(); }
    else FAIL("borrow/return flow failed");

    TEST("Search by title (partial)"); total++;
    auto results = lib.searchByTitle("Clean");
    if (!results.empty() && results[0]->getTitle().find("Clean") != string::npos) {
        passed++; PASS();
    } else FAIL("title search failed");

    cout << "\nTest Summary: " << passed << " / " << total << " passed\n";
    if (passed == total) cout << "ALL TESTS PASSED ✓\n";
    else cout << "Some tests failed ✗\n\n";
}

// ──────────────────────────────────────────────
// Main Program
// ──────────────────────────────────────────────
int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "--test") {
        runAllTests();
        return 0;
    }

    Library lib;

    // Sample data
    lib.addBook({"ISBN001", "The C++ Programming Language", "Bjarne Stroustrup", 2013});
    lib.addBook({"ISBN002", "Clean Code", "Robert C. Martin", 2008});
    lib.addBook({"ISBN003", "Effective Modern C++", "Scott Meyers", 2014});

    User* currentUser = nullptr;
    string line, username, password, isbn, title, author;
    int choice;

    cout << "Welcome to the Library Management System\n";

    while (true) {
        cout << "\nMenu:\n"
             << "  1. Register   2. Login   3. Logout\n"
             << "  4. Add Book   5. Show All Books\n"
             << "  6. Search by Title   7. Search by Author\n"
             << "  8. Borrow Book   9. Return Book   10. My Borrowed Books\n"
             << "  0. Exit\n\nChoice: ";

        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 0) break;

        switch (choice) {
            case 1:
                cout << "Username: "; getline(cin, username);
                cout << "Password: "; getline(cin, password);
                lib.registerUser(username, password);
                break;

            case 2:
                cout << "Username: "; getline(cin, username);
                cout << "Password: "; getline(cin, password);
                currentUser = lib.login(username, password);
                break;

            case 3:
                currentUser = nullptr;
                cout << "Logged out.\n";
                break;

            case 4:
                cout << "ISBN:   "; getline(cin, isbn);
                cout << "Title:  "; getline(cin, title);
                cout << "Author: "; getline(cin, author);
                cout << "Year:   "; int y; cin >> y; cin.ignore();
                lib.addBook({isbn, title, author, y});
                break;

            case 5: lib.displayAllBooks(); break;

            case 6:
                cout << "Enter title (partial ok): "; getline(cin, line);
                for (auto* b : lib.searchByTitle(line)) b->display();
                break;

            case 7:
                cout << "Enter author (partial ok): "; getline(cin, line);
                for (auto* b : lib.searchByAuthor(line)) b->display();
                break;

            case 8:
                if (!currentUser) { cout << "Please login first.\n"; break; }
                cout << "ISBN to borrow: "; getline(cin, isbn);
                lib.borrowBook(*currentUser, isbn);
                break;

            case 9:
                if (!currentUser) { cout << "Please login first.\n"; break; }
                cout << "ISBN to return: "; getline(cin, isbn);
                lib.returnBook(*currentUser, isbn);
                break;

            case 10:
                if (!currentUser) { cout << "Please login first.\n"; break; }
                currentUser->displayBorrowed();
                break;

            default:
                cout << "Invalid option.\n";
        }
    }

    cout << "\nThank you for using the Library System. Goodbye!\n";
    return 0;
}