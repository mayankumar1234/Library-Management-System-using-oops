#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

// Book class to represent individual books
class Book {
private:
    int bookId;
    string title;
    string author;
    int totalQuantity;
    int availableQuantity;
    vector<int> issuedToUserIds; // Store all users who have issued this book

public:
    // Constructor
    Book(int id, string t, string a, int qty = 1) : bookId(id), title(t), author(a), totalQuantity(qty), availableQuantity(qty) {}
    
    // Getters
    int getBookId() const { return bookId; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    int getTotalQuantity() const { return totalQuantity; }
    int getAvailableQuantity() const { return availableQuantity; }
    int getIssuedQuantity() const { return totalQuantity - availableQuantity; }
    bool isAvailable() const { return availableQuantity > 0; }
    bool isIssuedToUser(int userId) const {
        return find(issuedToUserIds.begin(), issuedToUserIds.end(), userId) != issuedToUserIds.end();
    }
    
    // 
    void setTitle(string t) { title = t; }
    void setAuthor(string a) { author = a; }
    void setTotalQuantity(int qty) { 
        totalQuantity = qty; 
        if (availableQuantity > totalQuantity) {
            availableQuantity = totalQuantity;
        }
    }
    
    bool issueBook(int userId) { 
        if (availableQuantity > 0 && !isIssuedToUser(userId)) {
            availableQuantity--;
            issuedToUserIds.push_back(userId);
            return true;
        }
        return false;
    }
    
    bool returnBook(int userId) { 
        auto it = find(issuedToUserIds.begin(), issuedToUserIds.end(), userId);
        if (it != issuedToUserIds.end()) {
            availableQuantity++;
            issuedToUserIds.erase(it);
            return true;
        }
        return false;
    }
    
    // Display book details
    void displayBook() const {
        cout << "ID: " << bookId << " | Title: " << title 
             << " | Author: " << author 
             << " | Total: " << totalQuantity
             << " | Available: " << availableQuantity
             << " | Status: " << (availableQuantity > 0 ? "Available" : "Out of Stock") << endl;
    }
};

// User class to represent library users
class User {
private:
    int userId;
    string name;
    vector<int> borrowedBooks;

public:
    // Constructor
    User(int id, string n) : userId(id), name(n) {}
    
    // Getters
    int getUserId() const { return userId; }
    string getName() const { return name; }
    vector<int> getBorrowedBooks() const { return borrowedBooks; }
    
    // Add borrowed book
    void addBorrowedBook(int bookId) {
        borrowedBooks.push_back(bookId);
    }
    
    // Remove borrowed book
    void removeBorrowedBook(int bookId) {
        borrowedBooks.erase(remove(borrowedBooks.begin(), borrowedBooks.end(), bookId), borrowedBooks.end());
    }
    
    // Display user details
    void displayUser() const {
        cout << "User ID: " << userId << " | Name: " << name 
             << " | Books Borrowed: " << borrowedBooks.size() << endl;
    }
};

// Transaction class to keep track of book transactions
class Transaction {
private:
    int transactionId;
    int userId;
    int bookId;
    string type; // "Issue" or "Return"
    string date;

public:
    Transaction(int tId, int uId, int bId, string t, string d) 
        : transactionId(tId), userId(uId), bookId(bId), type(t), date(d) {}
    
    void displayTransaction() const {
        cout << "T-ID: " << transactionId << " | User ID: " << userId 
             << " | Book ID: " << bookId << " | Type: " << type 
             << " | Date: " << date << endl;
    }
};

// Admin class for authentication
class Admin {
private:
    string username;
    string password;

public:
    Admin(string u, string p) : username(u), password(p) {}
    
    bool authenticate(string u, string p) const {
        return (username == u && password == p);
    }
};

// Main Library System class
class LibrarySystem {
private:
    vector<Book> books;
    vector<User> users;
    vector<Transaction> transactions;
    vector<Admin> admins;
    int nextBookId;
    int nextUserId;
    int nextTransactionId;

public:
    // Constructor
    LibrarySystem() : nextBookId(1), nextUserId(1), nextTransactionId(1) {
        // Add admin credentials
        admins.push_back(Admin("admin", "admin123"));
        
        // Add some sample data
        addBook("Mahabharata", "VedVyas");
        addBook("Godan", "Munshi Premchand");
        addBook("Kankaal", "Jayshankar Prasad");
        addBook("Gunaaho Ka Devta", "Dharmveer Bharti");
        
        addUser("Abhay Bajpai");
        addUser("Mayank Kumar");
        addUser("Aditya Raj Dixit");
    }
    
    // Authentication functions
    bool authenticateAdmin(string username, string password) {
        for (const auto& admin : admins) {
            if (admin.authenticate(username, password)) {
                return true;
            }
        }
        return false;
    }
    
    bool authenticateUser(int userId) {
        return find_if(users.begin(), users.end(), 
                      [userId](const User& u) { return u.getUserId() == userId; }) != users.end();
    }
    
    // Admin Functions
    void addBook(string title, string author, int quantity = 1) {
        books.push_back(Book(nextBookId++, title, author, quantity));
        cout << "Book added successfully with quantity: " << quantity << endl;
    }
    
    void removeBook(int bookId) {
        auto it = find_if(books.begin(), books.end(), 
                         [bookId](const Book& b) { return b.getBookId() == bookId; });
        
        if (it != books.end()) {
            if (it->getIssuedQuantity() > 0) {
                cout << "Cannot remove book - " << it->getIssuedQuantity() 
                     << " copies are currently issued!" << endl;
                return;
            }
            books.erase(it);
            cout << "Book removed successfully!" << endl;
        } else {
            cout << "Book not found!" << endl;
        }
    }
    
    void updateBook(int bookId, string newTitle, string newAuthor, int newQuantity = -1) {
        auto it = find_if(books.begin(), books.end(), 
                         [bookId](Book& b) { return b.getBookId() == bookId; });
        
        if (it != books.end()) {
            it->setTitle(newTitle);
            it->setAuthor(newAuthor);
            if (newQuantity > 0) {
                if (newQuantity < it->getIssuedQuantity()) {
                    cout << "Warning: New quantity (" << newQuantity 
                         << ") is less than currently issued copies (" 
                         << it->getIssuedQuantity() << "). Setting to minimum required." << endl;
                    it->setTotalQuantity(it->getIssuedQuantity());
                } else {
                    it->setTotalQuantity(newQuantity);
                }
            }
            cout << "Book updated successfully!" << endl;
        } else {
            cout << "Book not found!" << endl;
        }
    }
    
    void viewAllBooks() {
        cout << "\n========== ALL BOOKS ==========" << endl;
        if (books.empty()) {
            cout << "No books in the library." << endl;
            return;
        }
        for (const auto& book : books) {
            book.displayBook();
        }
    }
    
    void viewAllUsers() {
        cout << "\n========== ALL USERS ==========" << endl;
        if (users.empty()) {
            cout << "No users registered." << endl;
            return;
        }
        for (const auto& user : users) {
            user.displayUser();
        }
    }
    
    void viewTransactions() {
        cout << "\n========== TRANSACTIONS ==========" << endl;
        if (transactions.empty()) {
            cout << "No transactions found." << endl;
            return;
        }
        for (const auto& transaction : transactions) {
            transaction.displayTransaction();
        }
    }
    
    // User Functions
    void addUser(string name) {
        users.push_back(User(nextUserId++, name));
    }
    
    void searchBooks(string query) {
        cout << "\n========== SEARCH RESULTS ==========" << endl;
        bool found = false;
        
        for (const auto& book : books) {
            if (book.getTitle().find(query) != string::npos || 
                book.getAuthor().find(query) != string::npos) {
                book.displayBook();
                found = true;
            }
        }
        
        if (!found) {
            cout << "No books found matching: " << query << endl;
        }
    }
    
    void issueBook(int userId, int bookId) {
        // Find user
        auto userIt = find_if(users.begin(), users.end(), 
                             [userId](User& u) { return u.getUserId() == userId; });
        
        // Find book
        auto bookIt = find_if(books.begin(), books.end(), 
                             [bookId](Book& b) { return b.getBookId() == bookId; });
        
        if (userIt == users.end()) {
            cout << "User not found!" << endl;
            return;
        }
        
        if (bookIt == books.end()) {
            cout << "Book not found!" << endl;
            return;
        }
        
        if (!bookIt->isAvailable()) {
            cout << "Book is out of stock! Available copies: " << bookIt->getAvailableQuantity() << endl;
            return;
        }
        
        if (bookIt->isIssuedToUser(userId)) {
            cout << "You have already issued this book!" << endl;
            return;
        }
        
        // Issue the book
        if (bookIt->issueBook(userId)) {
            userIt->addBorrowedBook(bookId);
            transactions.push_back(Transaction(nextTransactionId++, userId, bookId, "Issue", "2024-01-01"));
            cout << "Book issued successfully! Remaining copies: " << bookIt->getAvailableQuantity() << endl;
        } else {
            cout << "Failed to issue book!" << endl;
        }
    }
    
    void returnBook(int userId, int bookId) {
        // Find user
        auto userIt = find_if(users.begin(), users.end(), 
                             [userId](User& u) { return u.getUserId() == userId; });
        
        // Find book
        auto bookIt = find_if(books.begin(), books.end(), 
                             [bookId](Book& b) { return b.getBookId() == bookId; });
        
        if (userIt == users.end()) {
            cout << "User not found!" << endl;
            return;
        }
        
        if (bookIt == books.end()) {
            cout << "Book not found!" << endl;
            return;
        }
        
        if (!bookIt->isIssuedToUser(userId)) {
            cout << "This book is not issued to you!" << endl;
            return;
        }
        
        // Return the book
        if (bookIt->returnBook(userId)) {
            userIt->removeBorrowedBook(bookId);
            transactions.push_back(Transaction(nextTransactionId++, userId, bookId, "Return", "2024-01-01"));
            cout << "Book returned successfully! Available copies now: " << bookIt->getAvailableQuantity() << endl;
        } else {
            cout << "Failed to return book!" << endl;
        }
    }
    
    void viewBorrowedBooks(int userId) {
        auto userIt = find_if(users.begin(), users.end(), 
                             [userId](const User& u) { return u.getUserId() == userId; });
        
        if (userIt == users.end()) {
            cout << "User not found!" << endl;
            return;
        }
        
        cout << "\n========== BORROWED BOOKS ==========" << endl;
        vector<int> borrowedBooks = userIt->getBorrowedBooks();
        
        if (borrowedBooks.empty()) {
            cout << "No books borrowed by this user." << endl;
            return;
        }
        
        for (int bookId : borrowedBooks) {
            auto bookIt = find_if(books.begin(), books.end(), 
                                 [bookId](const Book& b) { return b.getBookId() == bookId; });
            if (bookIt != books.end()) {
                bookIt->displayBook();
            }
        }
    }
    
    // Display available users for selection
    void displayUsers() {
        cout << "\n========== SELECT USER ==========" << endl;
        for (const auto& user : users) {
            cout << user.getUserId() << ". " << user.getName() << endl;
        }
    }
};

// Main function with menu system
int main() {
    LibrarySystem library;
    int choice;
    
    while (true) {
        cout << "\n===============================================" << endl;
        cout << "         LIBRARY MANAGEMENT SYSTEM" << endl;
        cout << "===============================================" << endl;
        cout << "1. Admin Panel" << endl;
        cout << "2. User Panel" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        
        // Input validation
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter a number." << endl;
            continue;
        }
        
        switch (choice) {
            case 1: {
                // Admin Panel - Require Authentication
                string username, password;
                cout << "\n========== ADMIN LOGIN ==========" << endl;
                cout << "Username: ";
                cin >> username;
                cout << "Password: ";
                cin >> password;
                
                if (!library.authenticateAdmin(username, password)) {
                    cout << "Invalid credentials! Access denied." << endl;
                    break;
                }
                
                cout << "Login successful! Welcome Admin." << endl;
                
                bool adminMenu = true;
                while (adminMenu) {
                    cout << "\n========== ADMIN PANEL ==========" << endl;
                    cout << "1. Add Book" << endl;
                    cout << "2. Remove Book" << endl;
                    cout << "3. Update Book" << endl;
                    cout << "4. View All Books" << endl;
                    cout << "5. View All Users" << endl;
                    cout << "6. View Transactions" << endl;
                    cout << "7. Back to Main Menu" << endl;
                    cout << "Enter your choice: ";
                    
                    int adminChoice;
                    if (!(cin >> adminChoice)) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Invalid input! Please enter a number." << endl;
                        continue;
                    }
                    
                    switch (adminChoice) {
                        case 1: {
                            string title, author;
                            int quantity;
                            cout << "Enter book title: ";
                            cin.ignore();
                            getline(cin, title);
                            cout << "Enter author name: ";
                            getline(cin, author);
                            cout << "Enter quantity: ";
                            if (!(cin >> quantity) || quantity <= 0) {
                                cin.clear();
                                cin.ignore(10000, '\n');
                                cout << "Invalid quantity! Please enter a positive number." << endl;
                                break;
                            }
                            library.addBook(title, author, quantity);
                            break;
                        }
                        case 2: {
                            int bookId;
                            library.viewAllBooks();
                            cout << "Enter book ID to remove: ";
                            if (!(cin >> bookId)) {
                                cin.clear();
                                cin.ignore(10000, '\n');
                                cout << "Invalid input! Please enter a number." << endl;
                                break;
                            }
                            library.removeBook(bookId);
                            break;
                        }
                        case 3: {
                            int bookId, newQuantity;
                            string newTitle, newAuthor;
                            library.viewAllBooks();
                            cout << "Enter book ID to update: ";
                            if (!(cin >> bookId)) {
                                cin.clear();
                                cin.ignore(10000, '\n');
                                cout << "Invalid input! Please enter a number." << endl;
                                break;
                            }
                            cout << "Enter new title: ";
                            cin.ignore();
                            getline(cin, newTitle);
                            cout << "Enter new author: ";
                            getline(cin, newAuthor);
                            cout << "Enter new quantity (0 to keep current): ";
                            if (!(cin >> newQuantity) || newQuantity < 0) {
                                cin.clear();
                                cin.ignore(10000, '\n');
                                cout << "Invalid quantity! Please enter a non-negative number." << endl;
                                break;
                            }
                            library.updateBook(bookId, newTitle, newAuthor, newQuantity);
                            break;
                        }
                        case 4:
                            library.viewAllBooks();
                            break;
                        case 5:
                            library.viewAllUsers();
                            break;
                        case 6:
                            library.viewTransactions();
                            break;
                        case 7:
                            adminMenu = false;  // Exit admin menu
                            break;
                        default:
                            cout << "Invalid choice! Please enter a number between 1-7." << endl;
                    }
                }
                break;
            }
            case 2: {
                // User Panel - Show available users first
                int userId;
                cout << "\n========== USER LOGIN ==========" << endl;
                library.displayUsers();
                cout << "Enter your User ID to login: ";
                
                if (!(cin >> userId)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Invalid input! Please enter a number." << endl;
                    break;
                }
                
                if (!library.authenticateUser(userId)) {
                    cout << "Invalid User ID! Access denied." << endl;
                    break;
                }
                
                cout << "Login successful! Welcome User." << endl;
                
                bool userMenu = true;
                while (userMenu) {
                    cout << "\n========== USER PANEL ==========" << endl;
                    cout << "1. Search Books" << endl;
                    cout << "2. Issue Book" << endl;
                    cout << "3. Return Book" << endl;
                    cout << "4. View My Borrowed Books" << endl;
                    cout << "5. Back to Main Menu" << endl;
                    cout << "Enter your choice: ";
                    
                    int userChoice;
                    if (!(cin >> userChoice)) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Invalid input! Please enter a number." << endl;
                        continue;
                    }
                    
                    switch (userChoice) {
                        case 1: {
                            string query;
                            cout << "Enter book title or author to search: ";
                            cin.ignore();
                            getline(cin, query);
                            library.searchBooks(query);
                            break;
                        }
                        case 2: {
                            int bookId;
                            library.viewAllBooks();
                            cout << "Enter book ID to issue: ";
                            if (!(cin >> bookId)) {
                                cin.clear();
                                cin.ignore(10000, '\n');
                                cout << "Invalid input! Please enter a number." << endl;
                                break;
                            }
                            library.issueBook(userId, bookId);
                            break;
                        }
                        case 3: {
                            int bookId;
                            library.viewBorrowedBooks(userId);
                            cout << "Enter book ID to return: ";
                            if (!(cin >> bookId)) {
                                cin.clear();
                                cin.ignore(10000, '\n');
                                cout << "Invalid input! Please enter a number." << endl;
                                break;
                            }
                            library.returnBook(userId, bookId);
                            break;
                        }
                        case 4: {
                            library.viewBorrowedBooks(userId);
                            break;
                        }
                        case 5:
                            userMenu = false;  // Exit user menu
                            break;
                        default:
                            cout << "Invalid choice! Please enter a number between 1-5." << endl;
                    }
                }
                break;
            }
            case 3:
                cout << "Thank you for using Library Management System!" << endl;
                return 0;
            default:
                cout << "Invalid choice! Please enter 1, 2, or 3." << endl;
        }
    }
    
    return 0;
}