// ============================================================
// Task 2: Library Book Management System
// Hash Table of size 10 | Hash Function: Book ID % Table Size
// Collision handling: Separate Chaining (linked list per slot)
// ============================================================
#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

// One book record, also a node in a chain
struct Node {
    int id;
    string bookTitle;
    string authorName;
    Node* next;

    Node(int i, string a, string b) {
        id = i;
        bookTitle = a;
        authorName = b;
        next = NULL;
    }
};

class HashTable {
private:
    Node* table[TABLE_SIZE];

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++)
            table[i] = NULL;
    }

    ~HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            Node* cur = table[i];
            while (cur != NULL) {
                Node* temp = cur;
                cur = cur->next;
                delete temp;
            }
        }
    }

    // Insert at the end of the chain
    void insert(int id, string a, string b) {
        int index = hashFunction(id);
        Node* newNode = new Node(id, a, b);

        if (table[index] == NULL) {
            table[index] = newNode;
        } else {
            Node* cur = table[index];
            while (cur->next != NULL)
                cur = cur->next;
            cur->next = newNode;
            cout << "  (Collision at index " << index << " for ID " << id << " - chained)\n";
        }
    }

    // Search by ID
    void search(int id) {
        int index = hashFunction(id);
        Node* cur = table[index];
        while (cur != NULL) {
            if (cur->id == id) {
                cout << "Found at index " << index << ": "
                     << cur->id << " | " << cur->bookTitle << " | " << cur->authorName << endl;
                return;
            }
            cur = cur->next;
        }
        cout << "ID " << id << " not found.\n";
    }

    // Delete by ID
    void remove(int id) {
        int index = hashFunction(id);
        Node* cur = table[index];
        Node* prev = NULL;
        while (cur != NULL) {
            if (cur->id == id) {
                if (prev == NULL) table[index] = cur->next;
                else prev->next = cur->next;
                delete cur;
                cout << "ID " << id << " deleted.\n";
                return;
            }
            prev = cur;
            cur = cur->next;
        }
        cout << "ID " << id << " not found.\n";
    }

    void display() {
        cout << "\n----- Hash Table -----\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "[" << i << "] ";
            Node* cur = table[i];
            if (cur == NULL) cout << "Empty";
            while (cur != NULL) {
                cout << "(" << cur->id << ", " << cur->bookTitle << ", " << cur->authorName << ")";
                if (cur->next != NULL) cout << " -> ";
                cur = cur->next;
            }
            cout << endl;
        }
    }
};

int main() {
    HashTable ht;

    cout << "Inserting records...\n";
    ht.insert(301, "Data Structures", "Mark Allen");
    ht.insert(311, "C++ Programming", "Bjarne");
    ht.insert(321, "Database Systems", "Elmasri");
    ht.insert(305, "Computer Networks", "Tanenbaum");
    ht.insert(315, "Operating Systems", "Galvin");
    ht.insert(308, "Artificial Intelligence", "Russell");
    ht.display();

    cout << "\n--- Search ---\n";
    ht.search(311);
    ht.search(305);
    ht.search(999);

    cout << "\n--- Delete ---\n";
    ht.remove(311);
    ht.display();

    return 0;
}
