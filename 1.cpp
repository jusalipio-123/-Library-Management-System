#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip> // for table formatting


using namespace std;

// ===================== Validation =====================

// this is for validation of name so that we can avoid errors
bool isValidName(const string &s) {
    if (s.empty()) return false;
    bool hasAlpha = false;
    for (char ch : s) {
        unsigned char c = static_cast<unsigned char>(ch);
        if (isalpha(c)) hasAlpha = true;
        if (!(isalpha(c) || c == ' ' || c == '-' || c == '\'' || c == '.')) return false;
    }
    return hasAlpha;
}

// this is for ISBN validation, it must consist of numbers only
bool isValidISBN(const string &s) {
    if (s.empty()) return false;
    for (char ch : s) {
        if (!isdigit(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

// this is for UserID validation (alphanumeric only, no spaces/symbols)
bool isValidUserID(const string &s) {
    if (s.empty()) return false;
    for (char ch : s) {
        if (!isalnum(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

// ===================== Book Class =====================
class Book {
private:
    string title;
    string author;
    string isbn;
    bool available; // true = available, false = borrowed
public:
    Book() {}
    Book(string t, string a, string i, bool av = true) {
        title = t;
        author = a;
        isbn = i;
        available = av;
    }

    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    string getIsbn() const { return isbn; }
    bool isAvailable() const { return available; }

    void setTitle(string t) { title = t; }
    void setAuthor(string a) { author = a; }
    void setIsbn(string i) { isbn = i; }
    void setAvailability(bool av) { available = av; }

    string toString() const {
        return title + "|" + author + "|" + isbn + "|" + (available ? "1" : "0");
    }

    static Book fromString(string line) {
        Book b;
        size_t p1 = line.find("|");
        size_t p2 = line.find("|", p1 + 1);
        size_t p3 = line.find("|", p2 + 1);
        b.title = line.substr(0, p1);
        b.author = line.substr(p1 + 1, p2 - p1 - 1);
        b.isbn = line.substr(p2 + 1, p3 - p2 - 1);
        b.available = (line.substr(p3 + 1) == "1");
        return b;
    }
};

// ===================== LibraryUser Class =====================
class LibraryUser {
private:
    string userID;
    string name;
    vector<string> borrowedBooks; 
public:
    LibraryUser() {}
    LibraryUser(string id, string n) {
        userID = id;
        name = n;
    }

    string getUserID() const { return userID; }
    string getName() const { return name; }
    vector<string> getBorrowedBooks() const { return borrowedBooks; }

    void borrowBook(string isbn) {
        borrowedBooks.push_back(isbn);
    }

    void returnBook(string isbn) {
        borrowedBooks.erase(remove(borrowedBooks.begin(), borrowedBooks.end(), isbn), borrowedBooks.end());
    }

    void displayBorrowedBooks() const {
        cout << "Borrowed Books of " << name << " (ID: " << userID << "):\n";
        if (borrowedBooks.empty()) {
            cout << "  None\n";
        } else {
            for (string isbn : borrowedBooks) {
                cout << "  ISBN: " << isbn << endl;
            }
        }
    }

    string toString() const {
        string data = userID + "|" + name + "|";
        for (size_t i = 0; i < borrowedBooks.size(); i++) {
            data += borrowedBooks[i];
            if (i < borrowedBooks.size() - 1) data += ",";
        }
        return data;
    }

    static LibraryUser fromString(string line) {
        LibraryUser u;
        size_t p1 = line.find("|");
        size_t p2 = line.find("|", p1 + 1);
        u.userID = line.substr(0, p1);
        u.name = line.substr(p1 + 1, p2 - p1 - 1);
        string borrowed = line.substr(p2 + 1);
        size_t pos = 0;
        while ((pos = borrowed.find(",")) != string::npos) {
            u.borrowedBooks.push_back(borrowed.substr(0, pos));
            borrowed.erase(0, pos + 1);
        }
        if (!borrowed.empty()) u.borrowedBooks.push_back(borrowed);
        return u;
    }
};

// ===================== Library Class =====================
class Library {
private:
    vector<Book> books;
    vector<LibraryUser> users;

    const string bookFile = "books.txt";
    const string userFile = "users.txt";

public:
    
    Library() {
    loadBooks();
    preloadDefaultBooks(); // add default books if none exist
    loadUsers();
}

    

    void addBook(string t, string a, string i) {
        // prevent duplicate ISBN
        auto it = find_if(books.begin(), books.end(),
                          [i](Book &b) { return b.getIsbn() == i; });
        if (it != books.end()) {
            cout << "Error: ISBN already exists. Book not added.\n";
            return;
        }
        books.push_back(Book(t, a, i, true));
        cout << "Book added successfully!\n";
    }

    void removeBook(string isbn) {
        auto it = remove_if(books.begin(), books.end(),
                            [isbn](Book &b) { return b.getIsbn() == isbn; });
        if (it != books.end()) {
            books.erase(it, books.end());
            cout << "Book removed successfully!\n";
        } else {
            cout << "Book not found.\n";
        }
    }

    void displayAllBooks() {
        cout << "\n================================= All Books =================================\n";
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }

        cout << left << setw(30) << "Title"
             << setw(20) << "Author"
             << setw(15) << "ISBN"
             << setw(12) << "Status" << endl;
        cout << string(77, '-') << endl;

        for (Book &b : books) {
            cout << left << setw(30) << b.getTitle()
                 << setw(20) << b.getAuthor()
                 << setw(15) << b.getIsbn()
                 << setw(12) << (b.isAvailable() ? "Available" : "Borrowed")
                 << endl;
        }
        cout << endl;
    }

    void registerUser(string id, string n) {
        users.push_back(LibraryUser(id, n));
        cout << "User registered successfully!\n";
    }

    void removeUser(string id) {
        auto it = remove_if(users.begin(), users.end(),
                            [id](LibraryUser &u) { return u.getUserID() == id; });
        if (it != users.end()) {
            users.erase(it, users.end());
            cout << "User removed successfully!\n";
        } else {
            cout << "User not found.\n";
        }
        
    }

    void displayAllUsers() {
        cout << "\n================================= All Users =================================\n";
        if (users.empty()) {
            cout << "No users registered.\n";
            return;
        }

        cout << left << setw(15) << "User ID"
             << setw(25) << "Name"
             << "Borrowed Books (ISBNs)" << endl;
        cout << string(77, '-') << endl;

        for (LibraryUser &u : users) {
            cout << left << setw(15) << u.getUserID()
                 << setw(25) << u.getName();

            vector<string> borrowed = u.getBorrowedBooks();
            if (borrowed.empty()) {
                cout << "None";
            } else {
                for (size_t i = 0; i < borrowed.size(); i++) {
                    cout << borrowed[i];
                    if (i < borrowed.size() - 1) cout << ", ";
                }
            }
            cout << endl;
        }
        cout << endl;
    }

    void borrowBook(string isbn, string userID) {
        auto itBook = find_if(books.begin(), books.end(),
                              [isbn](Book &b) { return b.getIsbn() == isbn; });
        auto itUser = find_if(users.begin(), users.end(),
                              [userID](LibraryUser &u) { return u.getUserID() == userID; });

        if (itBook != books.end() && itUser != users.end()) {
            if (itBook->isAvailable()) {
                itBook->setAvailability(false);
                itUser->borrowBook(isbn);
                cout << "Book borrowed successfully!\n";
            } else {
                cout << "Book is already borrowed!\n";
            }
        } else {
            cout << "Book or User not found.\n";
        }
    }

    void returnBook(string isbn, string userID) {
        auto itBook = find_if(books.begin(), books.end(),
                              [isbn](Book &b) { return b.getIsbn() == isbn; });
        auto itUser = find_if(users.begin(), users.end(),
                              [userID](LibraryUser &u) { return u.getUserID() == userID; });

        if (itBook != books.end() && itUser != users.end()) {
            itBook->setAvailability(true);
            itUser->returnBook(isbn);
            cout << "Book returned successfully!\n";
        } else {
            cout << "Book or User not found.\n";
        }
    }
void preloadDefaultBooks() {
    if (books.empty()) {  // only preload if file has no books
        books.push_back(Book("Mockingbird", "Harper Lee", "9780061120084"));
        books.push_back(Book("Noli Me Tangere", "Dr. Jose Rizal", "9789712721495"));
        books.push_back(Book("Nearly Everything", "Bill Bryson", "9780767908170"));
        books.push_back(Book("History of Time", "Stephen Hawking", "9780553380163"));
        books.push_back(Book("Theory of Computation", "Michael Sipser", "9781133187790"));
        cout << "Default books loaded into the library.\n";
    }
}

    void displayBorrowedBooks(string userID) {
        auto itUser = find_if(users.begin(), users.end(),
                              [userID](LibraryUser &u) { return u.getUserID() == userID; });
        if (itUser != users.end()) {
            itUser->displayBorrowedBooks();
        } else {
            cout << "User not found.\n";
        }
    }

    void loadBooks() {
        ifstream in(bookFile);
        string line;
        while (getline(in, line)) {
            if (!line.empty()) {
                Book b = Book::fromString(line);
                // skip duplicate ISBNs when loading
                auto it = find_if(books.begin(), books.end(),
                                  [b](Book &bk) { return bk.getIsbn() == b.getIsbn(); });
                if (it == books.end()) {
                    books.push_back(b);
                }
            }
        }
        in.close();
    }

    void saveBooks() {
        ofstream out(bookFile);
        for (Book &b : books) out << b.toString() << endl;
        out.close();
    }

    void loadUsers() {
        ifstream in(userFile);
        string line;
        while (getline(in, line)) {
            if (!line.empty()) users.push_back(LibraryUser::fromString(line));
        }
        in.close();
    }

    void saveUsers() {
        ofstream out(userFile);
        for (LibraryUser &u : users) out << u.toString() << endl;
        out.close();
    }

    void saveAll() {
        saveBooks();
        saveUsers();
    }
};

// ===================== Main Menu =====================
int main() {
    Library library;
    int choice;
    string title, author, isbn, id, name;

    do {
    	cout << "\n=============================================================================";
        cout << "\n========================= LIBRARY MANAGEMENT SYSTEM =========================\n";
        cout << "=============================================================================\n";
        cout << "1. Add Book\n";
        cout << "2. Remove Book\n";
        cout << "3. Register User\n";
        cout << "4. Remove User\n";
        cout << "5. Borrow Book\n";
        cout << "6. Return Book\n";
        cout << "7. Display All Books\n";
        cout << "8. Display All Users\n";
        cout << "9. Display Borrowed Books (by User)\n";
        cout << "0. Quit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
        case 1:
            cout << "Enter Title: "; getline(cin, title);
            cout << "Enter Author: "; getline(cin, author);
            if (!isValidName(author)) {
                cout << "Invalid author name. Book not added.\n";
                break;
            }
            cout << "Enter ISBN: "; getline(cin, isbn);
            if (!isValidISBN(isbn)) {
                cout << "Invalid ISBN! Must contain numbers only. Book not added.\n";
                break;
            }
            library.addBook(title, author, isbn);
            break;
        case 2:
            cout << "Enter ISBN to remove: "; getline(cin, isbn);
            library.removeBook(isbn);
            break;
        case 3:
            cout << "Enter User ID: "; getline(cin, id);
            if (!isValidUserID(id)) {
                cout << "Invalid User ID! Must be alphanumeric only (no spaces or symbols).\n";
                break;
            }
            cout << "Enter Name: "; getline(cin, name);
            if (!isValidName(name)) {
                cout << "Invalid name! Must not contain numbers or invalid characters.\n";
                break;
            }
            library.registerUser(id, name);
            break;
        case 4:
            cout << "Enter User ID to remove: "; getline(cin, id);
            library.removeUser(id);
            break;
        case 5:
            cout << "Enter ISBN to borrow: "; getline(cin, isbn);
            cout << "Enter User ID: "; getline(cin, id);
            library.borrowBook(isbn, id);
            break;
        case 6:
            cout << "Enter ISBN to return: "; getline(cin, isbn);
            cout << "Enter User ID: "; getline(cin, id);
            library.returnBook(isbn, id);
            break;
        case 7:
            library.displayAllBooks();
            break;
        case 8:
            library.displayAllUsers();
            break;
        case 9:
            cout << "Enter User ID: "; getline(cin, id);
            library.displayBorrowedBooks(id);
            break;
        case 0:
            cout << "Saving data and quitting...Bye!\n";
            library.saveAll();
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
