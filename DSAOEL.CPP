#include <iostream>
#include <string>
#include <ctime>
#include <fstream>
using namespace std;




string spaces(const string &s) 
{
    size_t from_start = s.find_first_not_of(" \t\n\r");
    size_t from_end = s.find_last_not_of(" \t\n\r");
    if (from_start == string::npos) return "";
    return s.substr(from_start, from_end - from_start + 1);
}

struct Book 
{
    string title;
    string author;
    string isbn;
    bool isAvailable;
    Book* next;

    Book(string t, string a, string i) 
    {
        title = spaces(t);
        author = spaces(a);
        isbn = spaces(i);
        isAvailable = true;
        next = NULL;
    }
};


struct User 
{
    int id;
    string name;
    string contact;
    User* next;

    User(int i, string n, string c) 
    {
        id = i;
        name = spaces(n);
        contact = spaces(c);
        next = NULL;
    }
};


struct Transaction 
{
    int userId;
    string bookISBN;
    string type; 
    string timestamp;
    Transaction* next;

    Transaction(int uid, string isbn, string t) 
    {
        userId = uid;
        bookISBN = spaces(isbn);
        type = t;
        timestamp = getPresentTime();
        next = NULL;
    }

    string getPresentTime() 
    {
        time_t current = time(0);
        char* date_time = ctime(&current);
        return string(date_time);
    }
};


class LibrarySystem 
{
private:
    Book* bookHead;
    User* userHead;
    Transaction* transactionHead;
    int userCount;

public:
    LibrarySystem() 
    {
        bookHead = NULL;
        userHead = NULL;
        transactionHead = NULL;
        userCount = 0;
    }

    ~LibrarySystem() 
    {
        clearBooks();
        clearUsers();
        clearTransactions();
    }

    
    void addBook(string title, string author, string isbn) 
    {
        title = spaces(title);
        author = spaces(author);
        isbn = spaces(isbn);

        if (BookExists(isbn, title, author)) 
        {
            cout << " Book already exists!Try finding another book dude"<<endl;
            return;
        }

        Book* newBook = new Book(title, author, isbn);
        if (!bookHead)
            bookHead = newBook;
        else {
            Book* temp = bookHead;
            while (temp->next)
                temp = temp->next;
            temp->next = newBook;
        }
        cout << " Book '" << title << "' added!"<<endl;
    }

   
    bool BookExists(string isbn, string title, string author) 
    {
        Book* temp = bookHead;
        while (temp) {
            if (temp->isbn == isbn ||
                (temp->title == title && temp->author == author))
                return true;
            temp = temp->next;
        }
        return false;
    }

 
    void DisplayingAvailableBooks() 
    {
        if (!bookHead) {
            cout << "No books are available"<<endl;
            return;
        }
        cout << "\n=== AVAILABLE BOOKS ===\n";
        cout << "Title\t\tAuthor\t\tISBN\n";
        cout << "-----------------------------------------\n";
        Book* temp = bookHead;
        bool found = false;
        while (temp) {
            if (temp->isAvailable) 
            {
                found = true;
                cout << temp->title << "\t\t" << temp->author << "\t\t"
                     << temp->isbn << endl;
            }
            temp = temp->next;
        }
        if (!found) cout << "No available books right now!"<<endl;
    }

    
    void Add_User(string name, string contact) 
    {
        userCount++;
        User* newUser = new User(userCount, name, contact);

        if (!userHead)
            userHead = newUser;
        else {
            User* temp = userHead;
            while (temp->next)
                temp = temp->next;
            temp->next = newUser;
        }
        cout << " User '" << name << "' added with ID: " << userCount << endl;
    }

 
    void Borrow_Book(int userId, string isbn) 
    {
        User* user = Search_UserBy_ID(userId);
        Book* book = Search_BookBy_ISBN(isbn);

        if (!user) { 
            cout << " OOPS! User not found!"<<endl; 
            return;
         }
        if (!book) { 
            cout << " OOPS! Book not found!"<<endl; 
            return;
         }
        if (!book->isAvailable) 
        { cout << "This book is already borrowed!"<<endl; 
            return;
         }

        book->isAvailable = false;
        Add_Transaction(userId, isbn, "BORROW");
        cout  << user->name << " borrowed '" << book->title << "'\n";
    }


    void Return_Book(int userId, string isbn) 
    {
        User* user = Search_UserBy_ID(userId);
        Book* book = Search_BookBy_ISBN(isbn);

        if (!user)
         {
             cout << " User not found!,try again "<<endl; 
             return;
             }
        if (!book)
         {
             cout << " Book not found!"<<endl;
              return; 
            }
        if (book->isAvailable) 
        {
             cout << " This book is already available!"<<endl;
              return;
             }

      
        if (!Check_Book_Borrowedalready(userId, isbn)) 
        {
            cout << "You cannot return this book because you didn't borrow it!"<<endl;
            return;
        }

        book->isAvailable = true;
        Add_Transaction(userId, isbn, "RETURN");
        cout  << user->name << " returned '" << book->title << "'\n";
    }

    
    void Search_Book(string required_book) 
    {
        required_book = spaces(required_book);
        bool found = false;
        Book* temp = bookHead;
        while (temp) 
        {
            if (temp->title == required_book || temp->author == required_book || temp->isbn == required_book) 
            
            {
                cout << " Found " << temp->title << " | " << temp->author
                     << " | " << temp->isbn << " | "
                     << (temp->isAvailable ? "Available" : "Borrowed") << endl;
                found = true;
            }
            temp = temp->next;
        }
        if (!found) cout << "No matching book found!"<<endl;
    }

   
    void Search_User(string required_user) 
    {
        bool found = false;
        User* temp = userHead;
        while (temp) 
        {
            if (to_string(temp->id) == required_user || temp->name == required_user) 
            {
                cout << "User Found: ID " << temp->id << ", Name: "
                     << temp->name << ", Contact: " << temp->contact << endl;
                found = true;
            }
            temp = temp->next;
        }
        if (!found) cout << " No matching user found!"<<endl;
    }

   
    void sortBooks(bool byTitle = true) 
    {
        if (!bookHead) return;
        for (Book* i = bookHead; i && i->next; i = i->next) 
        {
            for (Book* j = i->next; j; j = j->next) 
            {
                bool condition = byTitle ? (i->title > j->title)
                                    : (i->author > j->author);
                if (condition) swapData(i, j);
            }
        }
        cout << " Books sorted by " << (byTitle ? "Title" : "Author") << "!\n";
    }

  
    void displayTransactions()
     {
        if (!transactionHead) 
        {
            cout << "No transactions until now"<<endl;
            return;
        }
        cout << "\n=== TRANSACTIONS ===\n";
        cout << "UserID\tISBN\tType\tTimestamp\n";
        cout << "-------------------------------------------\n";
        Transaction* temp = transactionHead;
        while (temp) 
        {
            cout << temp->userId << "\t" << temp->bookISBN << "\t"
                 << temp->type << "\t" << temp->timestamp;
            temp = temp->next;
        }
    }

private:
   
    bool Check_Book_Borrowedalready(int userId, string isbn) 
    {
        Transaction* temp = transactionHead;
        bool borrowed = false;
        while (temp) {
            if (temp->userId == userId && temp->bookISBN == isbn) {
                if (temp->type == "BORROW") borrowed = true;
                else if (temp->type == "RETURN") borrowed = false;
            }
            temp = temp->next;
        }
        return borrowed;
    }

    void swapData(Book* a, Book* b) {
        swap(a->title, b->title);
        swap(a->author, b->author);
        swap(a->isbn, b->isbn);
        swap(a->isAvailable, b->isAvailable);
    }

    void Add_Transaction(int uid, string isbn, string type) {
        Transaction* newT = new Transaction(uid, isbn, type);
        if (!transactionHead) transactionHead = newT;
        else {
            Transaction* temp = transactionHead;
            while (temp->next) temp = temp->next;
            temp->next = newT;
        }
    }

    Book* Search_BookBy_ISBN(string isbn) {
        Book* temp = bookHead;
        while (temp) {
            if (temp->isbn == isbn) return temp;
            temp = temp->next;
        }
        return NULL;
    }

    User* Search_UserBy_ID(int id) {
        User* temp = userHead;
        while (temp) {
            if (temp->id == id) return temp;
            temp = temp->next;
        }
        return NULL;
    }

    void clearBooks() {
        while (bookHead) {
            Book* temp = bookHead;
            bookHead = bookHead->next;
            delete temp;
        }
    }

    void clearUsers() {
        while (userHead) {
            User* temp = userHead;
            userHead = userHead->next;
            delete temp;
        }
    }

    void clearTransactions() {
        while (transactionHead) {
            Transaction* temp = transactionHead;
            transactionHead = transactionHead->next;
            delete temp;
        }
    }
};


void menu() {
    cout << "\n=== LIBRARY MENU ===\n";
    cout << "1. Add Book\n";
    cout << "2. Add User\n";
    cout << "3. Display Available Books\n";
    cout << "4. Borrow Book\n";
    cout << "5. Return Book\n";
    cout << "6. Search Book\n";
    cout << "7. Search User\n";
    cout << "8. Sort Books by Title\n";
    cout << "9. Sort Books by Author\n";
    cout << "10. Display Transactions\n";
    cout << "11. Exit\n";
    cout << "Choose option: ";
}


int main() {
    LibrarySystem lib;
    int choice;
    do {
        menu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                string title, author, isbn;
                cout << "Enter Title: "; getline(cin, title);
                cout << "Enter Author: "; getline(cin, author);
                cout << "Enter ISBN: "; getline(cin, isbn);
                lib.addBook(title, author, isbn);
                break;
            }
            case 2: {
                string name, contact;
                cout << "Enter Name: "; getline(cin, name);
                cout << "Enter Contact: "; getline(cin, contact);
                lib.Add_User(name, contact);
                break;
            }
            case 3:
                lib.DisplayingAvailableBooks();
                break;
            case 4: {
                int id; string isbn;
                cout << "Enter User ID: "; cin >> id; cin.ignore();
                cout << "Enter Book ISBN: "; getline(cin, isbn);
                lib.Borrow_Book(id, isbn);
                break;
            }
            case 5: {
                int id; string isbn;
                cout << "Enter User ID: "; cin >> id; cin.ignore();
                cout << "Enter Book ISBN: "; getline(cin, isbn);
                lib.Return_Book(id, isbn);
                break;
            }
            case 6: {
                string key;
                cout << "Enter Title/Author/ISBN: ";
                getline(cin, key);
                lib.Search_Book(key);
                break;
            }
            case 7: {
                string key;
                cout << "Enter User ID or Name: ";
                getline(cin, key);
                lib.Search_User(key);
                break;
            }
            case 8:
                lib.sortBooks(true);
                break;
            case 9:
                lib.sortBooks(false);
                break;
            case 10:
                lib.displayTransactions();
                break;
            case 11:
                cout << " Existing from Library Management System...\n";
                break;
            default:
                cout << "Invalid option!\n";
        }
    } while (choice != 11);
}
