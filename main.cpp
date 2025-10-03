#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Book {
private:
    string title;
    string author;
    bool isBorrowed;
public:
    Book(string t, string a) : title(t), author(a), isBorrowed(false) {}

    void display() {
        cout << "Title: " << title << ", Author: " << author;
        if(isBorrowed) cout << " (Borrowed)";
        cout << endl;
    }

    string getTitle() { return title; }
    bool getBorrowed() { return isBorrowed; }
    void borrowBook() { isBorrowed = true; }
    void returnBook() { isBorrowed = false; }
};

class Library {
private:
    vector<Book> books;
public:
    void addBook(Book b) { books.push_back(b); }

    void removeBook(string title) {
        for(int i = 0; i < books.size(); i++) {
            if(books[i].getTitle() == title) {
                books.erase(books.begin() + i);
                cout << "Removed \"" << title << "\" from library.\n";
                return;
            }
        }
        cout << "Book \"" << title << "\" not found.\n";
    }

    Book* searchBook(string title) {
        for(int i = 0; i < books.size(); i++) {
            if(books[i].getTitle() == title) return &books[i];
        }
        return nullptr;
    }

    void showBooks() {
        if(books.empty()) {
            cout << "Library has no books.\n";
            return;
        }
        cout << "Library books:\n";
        for(Book &b : books) b.display();
    }
};

class User {
private:
    string name;
    vector<Book*> borrowedBooks;
public:
    User(string n) : name(n) {}

    void borrowBook(Book &b) {
        if(!b.getBorrowed()) {
            borrowedBooks.push_back(&b);
            b.borrowBook();
            cout << name << " borrowed \"" << b.getTitle() << "\"\n";
        } else {
            cout << "Book \"" << b.getTitle() << "\" is already borrowed.\n";
        }
    }

    void returnBook(Book &b) {
        for(int i = 0; i < borrowedBooks.size(); i++) {
            if(borrowedBooks[i] == &b) {
                borrowedBooks.erase(borrowedBooks.begin() + i);
                b.returnBook();
                cout << name << " returned \"" << b.getTitle() << "\"\n";
                return;
            }
        }
        cout << name << " did not borrow \"" << b.getTitle() << "\"\n";
    }

    void showBorrowedBooks() {
        if(borrowedBooks.empty()) {
            cout << name << " has no borrowed books.\n";
            return;
        }
        cout << name << "'s borrowed books:\n";
        for(Book* b : borrowedBooks) cout << "- " << b->getTitle() << endl;
    }
};

int main() {
    Library lib;

    lib.addBook(Book("Book 1", "Author 1"));
    lib.addBook(Book("Book 2", "Author 2"));
    lib.addBook(Book("Book 3", "Author 3"));

    User user1("User 1");

    lib.showBooks();
    cout << endl;

    Book* b = lib.searchBook("Book 2");
    if(b) user1.borrowBook(*b);

    user1.showBorrowedBooks();
    cout << endl;

    user1.returnBook(*b);
    user1.showBorrowedBooks();
    cout << endl;

    lib.showBooks();

    return 0;
}
