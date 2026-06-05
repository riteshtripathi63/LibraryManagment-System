#include<iostream>
#include <bits/stdc++.h>
#include<fstream>
using namespace std;

// ===============================
// Book Class
// ===============================
class Book {
public:
    string title, author, isbn;
    bool available;

    Book(string t, string a, string i) {
        title = t;
        author = a;
        isbn = i;
        available = true;
    }

     void displayBook() {
         cout << "ISBN: " << isbn 
              << " | Title: " << title 
              << " | Author: " << author 
              << " | Available: " << (available ? "Yes" : "No") 
              << endl;
     }
};

// ===============================
// Member Class
// ===============================
class Member {
public:
    string name;
    int id;
    int issuedBooks;

    Member(string n, int i) {
        name = n;
        id = i;
        issuedBooks = 0;
    }

    void displayMember() {
        cout << "ID: " << id 
             << " | Name: " << name 
             << " | Books Issued: " << issuedBooks 
             << endl;
    }
};

// ===============================
// Transaction Class
// ===============================
class Transaction {
public:
    int memberId;
    string isbn;
    string date;

    Transaction(int mid, string i, string d) {
        memberId = mid;
        isbn = i;
        date = d;
    }
};

// ===============================
// Library Management Class
// ===============================
class Library {
    vector<Book> books;                  // Stores all books
    vector<Member> members;              // Stores all members
    map<int, vector<string>> issuedMap;  // Member ID -> List of issued ISBNs
    vector<Transaction> transactions;    // Stores issue/return history1

public:
    // Add new book
    void addBook(string t, string a, string i) {
        books.push_back(Book(t, a, i));
       // cout << "Book added successfully!\n";
    

    //saving info
         ofstream book("bab.txt",ios::app);
                
              book<< " | Title: " << t<<endl;
             book << " | Author: " << a<<endl; 
                book << "ISBN: " << i<<endl;

     cout<<"record saved successfully" <<endl;   
     }

    // Register new member
    void registerMember(string n, int id) {
        members.push_back(Member(n, id));
        cout << "Member registered successfully!\n";
    }

    // Search book by title
    void searchBook(string t) {
        cout << "\nSearch Results:\n";
        for (auto &b : books) {
            if (b.title.find(t) != string::npos) {
                b.displayBook();
            }
        }
    }

    // Sort books by title
    void sortBooks() {
        sort(books.begin(), books.end(), [](Book &b1, Book &b2) {
            return b1.title < b2.title;
        });
        cout << "Books sorted by title.\n";
    }

    // Issue book to member
    void issueBook(int memberId, string isbn) {
        for (auto &b : books) {
            if (b.isbn == isbn && b.available) {
                b.available = false;
                issuedMap[memberId].push_back(isbn);

                // Update member count
                for (auto &m : members) {
                    if (m.id == memberId) m.issuedBooks++;
                }

                // Record transaction
                transactions.push_back(Transaction(memberId, isbn, "2025-08-17"));

                cout << "Book issued successfully!\n";
                return;
            }
        }
        cout << "Book not available!\n";
    }

    // Return book
    void returnBook(int memberId, string isbn) {
        for (auto &b : books) {
            if (b.isbn == isbn && !b.available) {
                b.available = true;

                // Update member record
                for (auto &m : members) {
                    if (m.id == memberId) m.issuedBooks--;
                }

                cout << "Book returned successfully!\n";
                return;
            }
        }
        cout << "Invalid return request!\n";
    }

    // Display all books
     void displayBooks() {
         ifstream book("bab.txt");
         string line;
          while(!book.eof()) {
    getline(book,line);
    cout<<line<<endl;
   // book.close();
          }}
    //     cout << "\n--- Book List ---\n";
    //     for (auto &b : books) b.displayBook();
    //}
    

    // Display all members
    void displayMembers() {
        cout << "\n--- Member List ---\n";
        for (auto &m : members) m.displayMember();
    }

    // Display issued books
    void displayIssuedBooks() {
        cout << "\n--- Issued Books ---\n";
        for (auto &entry : issuedMap) {
            cout << "Member ID: " << entry.first << " -> ";
            for (auto &isbn : entry.second) cout << isbn << " ";
            cout << endl;
        }
    }
    // void deleteBookData(){
    //     cout<<"\n---enter the book name----\n";

    //     // cin >>"enter book name"<<books;
    //     (books.pop_back());

    // }
};

// ===============================
// Main Menu
// ===============================
int main() {
    Library lib;
    int choice;

    do {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Add Book\n";
        cout << "2. Register Member\n";
        cout << "3. Display Books\n";
        cout << "4. Display Members\n";
        cout << "5. Search Book\n";
        cout << "6. Sort Books\n";
        cout << "7. Issue Book\n";
        cout << "8. Return Book\n";
        cout << "9. Display Issued Books\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string t, a, i;
            cout << "Enter Title, Author, ISBN: ";
            cin.ignore();
            getline(cin, t);
            getline(cin, a);
            getline(cin, i);
            lib.addBook(t, a, i);
        }
        else if (choice == 2) {
            string n; int id;
            cout << "Enter Name and ID: ";
            cin.ignore();
            getline(cin, n);
            cin >> id;
            lib.registerMember(n, id);
        }
        else if (choice == 3) lib.displayBooks();
        else if (choice == 4) lib.displayMembers();
        else if (choice == 5) {
            string t;
            cout << "Enter title keyword: ";
            cin.ignore();
            getline(cin, t);
            lib.searchBook(t);
        }
        else if (choice == 6) lib.sortBooks();
        else if (choice == 7) {
            int id; string isbn;
            cout << "Enter Member ID and ISBN: ";
            cin >> id >> isbn;
            lib.issueBook(id, isbn);
        }
        else if (choice == 8) {
            int id; string isbn;
            cout << "Enter Member ID and ISBN: ";
            cin >> id >> isbn;
            lib.returnBook(id, isbn);
        }
        else if (choice == 9) lib.displayIssuedBooks();

    } while (choice != 0);

    cout << "Exiting Library System...\n";
    return 0;
}