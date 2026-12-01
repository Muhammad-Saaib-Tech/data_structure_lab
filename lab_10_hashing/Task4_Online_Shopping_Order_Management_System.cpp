// ============================================================
// Task 4: Online Shopping Order Management System
// Hash Table of size 10 | Hash Function: Order ID % Table Size
// Collision handling: Separate Chaining (linked list per slot)
// ============================================================
#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

// One order record, also a node in a chain
struct Node {
    int id;
    string customerName;
    string productName;
    Node* next;

    Node(int i, string a, string b) {
        id = i;
        customerName = a;
        productName = b;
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
                     << cur->id << " | " << cur->customerName << " | " << cur->productName << endl;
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
                cout << "(" << cur->id << ", " << cur->customerName << ", " << cur->productName << ")";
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
    ht.insert(501, "Ali", "Laptop");
    ht.insert(511, "Ahmed", "Mobile");
    ht.insert(521, "Sara", "Headphones");
    ht.insert(506, "Bilal", "Keyboard");
    ht.insert(516, "Ayesha", "Mouse");
    ht.insert(526, "Hassan", "Monitor");
    ht.insert(508, "Fatima", "Printer");
    ht.insert(518, "Usman", "Tablet");
    ht.display();

    cout << "\n--- Search ---\n";
    ht.search(511);
    ht.search(506);
    ht.search(999);

    cout << "\n--- Delete ---\n";
    ht.remove(511);
    ht.display();

    return 0;
}
