#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
#include <cctype>
using namespace std;

struct Book { int id; string title, author; bool available; int memberId; };
struct Member { int id; string name; };
vector<Book> books;
vector<Member> members;

int getNumber(const string& prompt) {
    int n;
    while (true) {
        cout << prompt;
        if (cin >> n) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return n; }
        cout << "Enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
string lowerText(string s) {
    transform(s.begin(), s.end(), s.begin(),
        [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}
void saveBooks() {
    ofstream f("books.txt");
    for (const auto& b : books)
        f << b.id << '\n' << b.title << '\n' << b.author << '\n'
          << b.available << '\n' << b.memberId << '\n';
}
void saveMembers() {
    ofstream f("members.txt");
    for (const auto& m : members) f << m.id << '\n' << m.name << '\n';
}
void loadData() {
    ifstream bf("books.txt");
    Book b;
    while (bf >> b.id) {
        bf.ignore(numeric_limits<streamsize>::max(), '\n');
        if (!getline(bf, b.title) || !getline(bf, b.author)) break;
        if (!(bf >> b.available >> b.memberId)) break;
        bf.ignore(numeric_limits<streamsize>::max(), '\n');
        books.push_back(b);
    }
    ifstream mf("members.txt");
    Member m;
    while (mf >> m.id) {
        mf.ignore(numeric_limits<streamsize>::max(), '\n');
        if (!getline(mf, m.name)) break;
        members.push_back(m);
    }
}
void addBook() {
    Book b;
    b.id = getNumber("Enter book ID: ");
    for (const auto& x : books) if (x.id == b.id) {
        cout << "Book ID already exists.\n"; return;
    }
    cout << "Enter title: "; getline(cin, b.title);
    cout << "Enter author: "; getline(cin, b.author);
    if (b.title.empty() || b.author.empty()) {
        cout << "Title and author cannot be empty.\n"; return;
    }
    b.available = true; b.memberId = 0;
    books.push_back(b); saveBooks();
    cout << "Book added successfully.\n";
}
void displayBooks() {
    if (books.empty()) { cout << "No books found.\n"; return; }
    cout << "\n--- BOOK LIST ---\n";
    for (const auto& b : books) {
        cout << "ID: " << b.id << "\nTitle: " << b.title
             << "\nAuthor: " << b.author
             << "\nStatus: " << (b.available ? "Available" : "Issued");
        if (!b.available) cout << "\nIssued to member ID: " << b.memberId;
        cout << "\n----------------------\n";
    }
}
void addMember() {
    Member m;
    m.id = getNumber("Enter member ID: ");
    for (const auto& x : members) if (x.id == m.id) {
        cout << "Member ID already exists.\n"; return;
    }
    cout << "Enter member name: "; getline(cin, m.name);
    if (m.name.empty()) { cout << "Name cannot be empty.\n"; return; }
    members.push_back(m); saveMembers();
    cout << "Member added successfully.\n";
}
void issueBook() {
    int bid = getNumber("Enter book ID: ");
    int mid = getNumber("Enter member ID: ");
    auto b = find_if(books.begin(), books.end(), [bid](const Book& x){ return x.id == bid; });
    auto m = find_if(members.begin(), members.end(), [mid](const Member& x){ return x.id == mid; });
    if (b == books.end()) { cout << "Book not found.\n"; return; }
    if (m == members.end()) { cout << "Member not found. Add member first.\n"; return; }
    if (!b->available) { cout << "Book is already issued.\n"; return; }
    b->available = false; b->memberId = mid; saveBooks();
    cout << "Book issued successfully to " << m->name << ".\n";
}
void returnBook() {
    int id = getNumber("Enter book ID to return: ");
    auto b = find_if(books.begin(), books.end(), [id](const Book& x){ return x.id == id; });
    if (b == books.end()) { cout << "Book not found.\n"; return; }
    if (b->available) { cout << "Book is already available.\n"; return; }
    b->available = true; b->memberId = 0; saveBooks();
    cout << "Book returned successfully.\n";
}
void searchBook() {
    cout << "\n1. Search by title\n2. Search by author\n";
    int choice = getNumber("Choose option: ");
    if (choice != 1 && choice != 2) { cout << "Invalid option.\n"; return; }
    string key; cout << "Enter search keyword: "; getline(cin, key);
    key = lowerText(key);
    bool found = false;
    for (const auto& b : books) {
        string value = lowerText(choice == 1 ? b.title : b.author);
        if (value.find(key) != string::npos) {
            cout << "\nID: " << b.id << "\nTitle: " << b.title
                 << "\nAuthor: " << b.author
                 << "\nStatus: " << (b.available ? "Available" : "Issued") << "\n";
            found = true;
        }
    }
    if (!found) cout << "No matching book found.\n";
}
int main() {
    loadData();
    int choice;
    do {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n"
             << "1. Add Book\n2. Display Books\n3. Add Member\n"
             << "4. Issue Book\n5. Return Book\n6. Search Book\n7. Exit\n";
        choice = getNumber("Enter choice: ");
        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: addMember(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: searchBook(); break;
            case 7: cout << "Thank you for using the system.\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 7);
    return 0;
}
