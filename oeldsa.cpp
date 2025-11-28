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
    string title, author, isbn;
    bool isAvailable;
    Book* next;

    Book(string t, string a, string i, bool av = true) 
    {
        title = spaces(t);
        author = spaces(a);
        isbn = spaces(i);
        isAvailable = av;
        next = NULL;
    }
};


struct User 
{
    int id;
    string name, contact;
    User* next;

    User(int i, string n, string c) {
        id = i;
        name = spaces(n);
        contact = spaces(c);
        next = NULL;
    }
};

struct Transaction 
{
    int userId;
    string bookISBN, type, timestamp;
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
        time_t now = time(0);
        char* dt = ctime(&now);
        return string(dt);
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

        LoadmyBooks();
    LoadtheUsers();
        loadTransactions();
    }

    ~LibrarySystem() 
    {
        SavemyBooks();
        SavetheUsers();
        saveTransactions();
    }

    void addBook(string title, string author, string isbn) 
    {
        if (BookExists(isbn, title, author)) {
            cout << " Book already exists!\n";
            return;
        }

        Book* newBook = new Book(title, author, isbn);
        if (!bookHead) bookHead = newBook;
        else {
            Book* temp = bookHead;
            while (temp->next) temp = temp->next;
            temp->next = newBook;
        }

        SavemyBooks();
        cout << " Book '" << title << "' added!\n";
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
        Book* temp = bookHead;
        cout << "\n=== AVAILABLE BOOKS ===\n";
        while (temp) {
            if (temp->isAvailable)
                cout << temp->title << " | " << temp->author << " | " << temp->isbn << endl;
            temp = temp->next;
        }
    }

 
    void Add_User(string name, string contact) 
    {
        userCount++;
        User* newUser = new User(userCount, name, contact);

        if (!userHead) userHead = newUser;
        else {
            User* temp = userHead;
            while (temp->next) temp = temp->next;
            temp->next = newUser;
        }

        SavetheUsers();
        cout << " User '" << name << "' added with ID: " << userCount << endl;
    }

   
    void Borrow_Book(int userId, string isbn)
     {
        User* user = Search_UserBy_ID(userId);
        Book* book = Search_BookBy_ISBN(isbn);

        if (!user) { 
            cout << " User not found!\n"; return; 
        }
        if (!book) { 
            cout << " Book not found!\n"; return;
         }
        if (!book->isAvailable) { cout << " Book already borrowed!\n"; return; 
        }

        book->isAvailable = false;
        Add_Transaction(userId, isbn, "BORROW");

        SavemyBooks();
        saveTransactions();

        cout << user->name << " borrowed '" << book->title << "'\n";
    }

    void Return_Book(int userId, string isbn) 
    {
        User* user = Search_UserBy_ID(userId);
        Book* book = Search_BookBy_ISBN(isbn);

        if (!user) 
        { 
            cout << " User not found!\n"; return;
         }
        if (!book) { 
            cout << " Book not found!\n"; return; 
        }

        if (book->isAvailable) {
            cout << " This book is already available!\n";
            return;
        }

        if (!Check_Book_Borrowedalready(userId, isbn)) 
        {
            cout << " You NEVER borrowed this book!\n";
            return;
        }

        book->isAvailable = true;
        Add_Transaction(userId, isbn, "RETURN");

        SavemyBooks();
        saveTransactions();

        cout << user->name << " returned '" << book->title << "'\n";
    }


    void Search_Book(string key) 
    {
        key = spaces(key);
        Book* temp = bookHead;
        bool found = false;

        while (temp) {
            if (temp->title == key || temp->author == key || temp->isbn == key) 
            {
                cout << temp->title << " | " << temp->author << " | " << temp->isbn
                     << " | " << (temp->isAvailable ? "Available" : "Borrowed") << endl;
                found = true;
            }
            temp = temp->next;
        }
        if (!found) cout << " No book found!\n";
    }

   
    void Search_User(string key) 
    {
        User* temp = userHead;
        bool found = false;

        while (temp) {
            if (to_string(temp->id) == key || temp->name == key) 
            {
                cout << "User: " << temp->id << " | " << temp->name << endl;
                found = true;
            }
            temp = temp->next;
        }
        if (!found) cout << " No user found!\n";
    }


    void sortBooks(bool byTitle = true) {
        for (Book* i = bookHead; i; i = i->next)
         {
            for (Book* j = i->next; j; j = j->next) 
            {
                bool condition = byTitle ? (i->title > j->title)
                                         : (i->author > j->author);
                if (condition) swapData(i, j);
            }
        }
        SavemyBooks();
        cout << " Books sorted!\n";
    }


    void displayTransactions()
     {
        Transaction* temp = transactionHead;
        cout << "\n=== TRANSACTION HISTORY ===\n";
        while (temp) {
            cout << temp->userId << " | " << temp->bookISBN << " | " 
                 << temp->type << " | " << temp->timestamp;
            temp = temp->next;
        }
    }

private:


    bool Check_Book_Borrowedalready(int userId, string isbn) 
    {
        Transaction* temp = transactionHead;
        bool borrowed = false;

        while (temp) {
            if (temp->userId == userId && temp->bookISBN == isbn) 
            {
                if (temp->type == "BORROW") borrowed = true;
                else borrowed = false;
            }
            temp = temp->next;
        }

        return borrowed;
    }

    
    void swapData(Book* a, Book* b) 
    {
        swap(a->title, b->title);
        swap(a->author, b->author);
        swap(a->isbn, b->isbn);
        swap(a->isAvailable, b->isAvailable);
    }

    void Add_Transaction(int uid, string isbn, string type) 
    {
        Transaction* t = new Transaction(uid, isbn, type);

        if (!transactionHead) transactionHead = t;
        else 
        {
            Transaction* temp = transactionHead;
            while (temp->next) temp = temp->next;
            temp->next = t;
        }
    }

 
    Book* Search_BookBy_ISBN(string isbn)
     {
        Book* temp = bookHead;
        while (temp) 
        {
            if (temp->isbn == isbn) return temp;
            temp = temp->next;
        }
        return NULL;
    }

    User* Search_UserBy_ID(int id) 
    {
        User* temp = userHead;
        while (temp) 
        {
            if (temp->id == id) return temp;
            temp = temp->next;
        }
        return NULL;
    }

    void SavemyBooks()
     {
        ofstream file("books.txt");
        Book* temp = bookHead;

        while (temp) 
        {
            file << temp->title << "|" << temp->author << "|" << temp->isbn << "|" 
                 << temp->isAvailable << endl;
            temp = temp->next;
        }
        file.close();
    }

  
    void LoadmyBooks() 
    {
        ifstream file("books.txt");
        if (!file)
         return;

        string t, a, i;
        bool av;

        while (getline(file, t, '|')) 
        {
            getline(file, a, '|');
            getline(file, i, '|');
            file >> av;
            file.ignore();

            addBook(t, a, i);
            Search_BookBy_ISBN(i)->isAvailable = av;
        }
        file.close();
    }


    void SavetheUsers() 
    {
        ofstream file("users.txt");
        User* temp = userHead;

        while (temp) {
            file << temp->id << "|" << temp->name << "|" << temp->contact << endl;
            temp = temp->next;
        }
    }

    void LoadtheUsers()
     {
        ifstream file("users.txt");
        if (!file) return;

        int id;
        string name, contact;

        while (file >> id) {
            file.ignore();
            getline(file, name, '|');
            getline(file, contact);

            Add_User(name, contact);
            Search_UserBy_ID(id)->id = id;
            userCount = id;
        }
    }

    void saveTransactions() 
    {
        ofstream file("transactions.txt");
        Transaction* temp = transactionHead;

        while (temp) 
        
        {
            file << temp->userId << "|" << temp->bookISBN << "|" 
                 << temp->type << "|" << temp->timestamp;
            temp = temp->next;
        }
    }

    void loadTransactions() {
        ifstream file("transactions.txt");
        if (!file) return;

        int id;
        string isbn, type, time;

        while (file >> id) 
        {
            file.ignore();
            getline(file, isbn, '|');
            getline(file, type, '|');
            getline(file, time);

            Transaction* t = new Transaction(id, isbn, type);
            t->timestamp = time;

            if (!transactionHead) transactionHead = t;
            else {
                Transaction* temp = transactionHead;
                while (temp->next) temp = temp->next;
                temp->next = t;
            }
        }
    }
};


void menu() 
{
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

int main() 
{
    LibrarySystem lib;
    int choice;

    do {
        menu();
        cin >> choice;
        cin.ignore();

        if (choice == 1) 
        {
            string t, a, i;
            cout << "Title: "; getline(cin, t);
            cout << "Author: "; getline(cin, a);
            cout << "ISBN: "; getline(cin, i);
            lib.addBook(t, a, i);
        }

        else if (choice == 2) 
        {
            string n, c;
            cout << "Name: "; getline(cin, n);
            cout << "Contact: "; getline(cin, c);
            lib.Add_User(n, c);
        }

        else if (choice == 3) lib.DisplayingAvailableBooks();

        else if (choice == 4) 
        {
            int id; string isbn;
            cout << "User ID: "; cin >> id;
            cin.ignore();
            cout << "ISBN: "; getline(cin, isbn);
            lib.Borrow_Book(id, isbn);
        }

        else if (choice == 5) 
        {
            int id; string isbn;
            cout << "User ID: "; cin >> id;
            cin.ignore();
            cout << "ISBN: "; getline(cin, isbn);
            lib.Return_Book(id, isbn);
        }

        else if (choice == 6) 
        {
            string key; 
            cout << "type book name to search: "; getline(cin, key);
            lib.Search_Book(key);
        }

        else if (choice == 7) 
        {
            string key;
            cout << "User ID or Name: "; getline(cin, key);
            lib.Search_User(key);
        }

        else if (choice == 8) lib.sortBooks(true);
        else if (choice == 9) lib.sortBooks(false);
        else if (choice == 10) lib.displayTransactions();

    } while (choice != 11);

    cout << " Exiting from the library mangement system\n";
}
