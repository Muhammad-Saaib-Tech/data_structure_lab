// Task 2: Library Book Management System
// Hash Table (size 10) + Separate Chaining (linked lists)
#include <iostream>
#include <string>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
    Book* next;
    Book(int i, string t, string a) : id(i), title(t), author(a), next(nullptr) {}
};

class HashTable {
    static const int SIZE = 10;
    Book* table[SIZE];

    int hashFunction(int id) const { return id % SIZE; }

public:
    HashTable() { for (int i = 0; i < SIZE; i++) table[i] = nullptr; }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            Book* cur = table[i];
            while (cur) { Book* t = cur; cur = cur->next; delete t; }
        }
    }

    bool insertBook(int id, string title, string author) {
        if (searchBook(id, false)) {
            cout << "  [!] Book ID " << id << " already exists. Insert cancelled.\n";
            return false;
        }
        int idx = hashFunction(id);
        Book* node = new Book(id, title, author);
        if (!table[idx]) table[idx] = node;
        else {
            Book* cur = table[idx];
            while (cur->next) cur = cur->next;
            cur->next = node;
        }
        cout << "  [+] Inserted Book ID " << id << " at index " << idx << "\n";
        return true;
    }

    Book* searchBook(int id, bool print = true) const {
        int idx = hashFunction(id);
        for (Book* cur = table[idx]; cur; cur = cur->next) {
            if (cur->id == id) {
                if (print)
                    cout << "  [?] Found at index " << idx << ": ID " << cur->id << ", \""
                         << cur->title << "\" by " << cur->author << "\n";
                return cur;
            }
        }
        if (print) cout << "  [?] Book ID " << id << " not found.\n";
        return nullptr;
    }

    bool deleteBook(int id) {
        int idx = hashFunction(id);
        Book* cur = table[idx];
        Book* prev = nullptr;
        while (cur) {
            if (cur->id == id) {
                if (prev) prev->next = cur->next;
                else table[idx] = cur->next;
                delete cur;
                cout << "  [-] Removed Book ID " << id << " from index " << idx << "\n";
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        cout << "  [-] Book ID " << id << " not found. Nothing removed.\n";
        return false;
    }

    bool updateBook(int id, string title, string author) {
        Book* b = searchBook(id, false);
        if (!b) { cout << "  [~] Book ID " << id << " not found. Nothing updated.\n"; return false; }
        b->title = title; b->author = author;
        cout << "  [~] Updated Book ID " << id << "\n";
        return true;
    }

    // Display all Book IDs according to their hash indexes
    void display() const {
        cout << "\n  ---- Hash Table ----\n";
        for (int i = 0; i < SIZE; i++) {
            cout << "  [" << i << "] ";
            Book* cur = table[i];
            if (!cur) cout << "empty";
            while (cur) {
                cout << cur->id << " (" << cur->title << ")";
                if (cur->next) cout << " -> ";
                cur = cur->next;
            }
            cout << "\n";
        }
        cout << "  --------------------\n";
    }
};

int main() {
    HashTable ht;
    cout << "=== TASK 2: Library Book Management ===\n";

    cout << "\n>> INSERTION\n";
    ht.insertBook(201, "Data Structures in C++", "Mark Weiss");
    ht.insertBook(211, "Clean Code",             "Robert Martin");
    ht.insertBook(221, "Algorithms",             "Robert Sedgewick");
    ht.insertBook(202, "Operating Systems",      "Silberschatz");
    ht.insertBook(212, "Database Systems",       "Ramez Elmasri");
    ht.insertBook(222, "Computer Networks",      "Andrew Tanenbaum");
    ht.insertBook(203, "Discrete Mathematics",   "Kenneth Rosen");
    ht.display();

    cout << "\n>> SEARCHING\n";
    ht.searchBook(221);
    ht.searchBook(999);

    cout << "\n>> UPDATING\n";
    ht.updateBook(211, "Clean Architecture", "Robert Martin");
    ht.searchBook(211);
    ht.display();

    cout << "\n>> DELETION\n";
    ht.deleteBook(211);
    ht.deleteBook(555);
    ht.display();
    return 0;
}
