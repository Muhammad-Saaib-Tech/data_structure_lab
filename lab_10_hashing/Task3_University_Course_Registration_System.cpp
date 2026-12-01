// ============================================================
// Task 3: University Course Registration System
// Hash Table of size 10 | Hash Function: Registration ID % Table Size
// Collision handling: Separate Chaining (linked list per slot)
// ============================================================
#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

// One registration record, also a node in a chain
struct Node {
    int id;
    string studentName;
    string courseCode;
    Node* next;

    Node(int i, string a, string b) {
        id = i;
        studentName = a;
        courseCode = b;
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
                     << cur->id << " | " << cur->studentName << " | " << cur->courseCode << endl;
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
                cout << "(" << cur->id << ", " << cur->studentName << ", " << cur->courseCode << ")";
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
    ht.insert(401, "Usman", "CS101");
    ht.insert(411, "Fatima", "AI201");
    ht.insert(421, "Hamza", "SE301");
    ht.insert(406, "Zain", "CS102");
    ht.insert(416, "Maryam", "AI202");
    ht.insert(426, "Hassan", "SE302");
    ht.insert(408, "Ayesha", "CS103");
    ht.display();

    cout << "\n--- Search ---\n";
    ht.search(411);
    ht.search(406);
    ht.search(999);

    cout << "\n--- Delete ---\n";
    ht.remove(411);
    ht.display();

    return 0;
}
