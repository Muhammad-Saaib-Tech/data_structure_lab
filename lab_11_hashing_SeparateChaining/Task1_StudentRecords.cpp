// Task 1: University Student Record Management System
// Hash Table (size 10) + Separate Chaining (linked lists)
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Student {
    int id;
    string name;
    string department;
    double gpa;
    Student* next;
    Student(int i, string n, string d, double g)
        : id(i), name(n), department(d), gpa(g), next(nullptr) {}
};

class HashTable {
    static const int SIZE = 10;
    Student* table[SIZE];

    int hashFunction(int id) const { return id % SIZE; }

public:
    HashTable() { for (int i = 0; i < SIZE; i++) table[i] = nullptr; }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            Student* cur = table[i];
            while (cur) { Student* t = cur; cur = cur->next; delete t; }
        }
    }

    // Insertion: add at the end of the chain
    bool insertStudent(int id, string name, string dept, double gpa) {
        if (searchStudent(id, false)) {
            cout << "  [!] Student ID " << id << " already exists. Insert cancelled.\n";
            return false;
        }
        int idx = hashFunction(id);
        Student* node = new Student(id, name, dept, gpa);
        if (!table[idx]) table[idx] = node;
        else {
            Student* cur = table[idx];
            while (cur->next) cur = cur->next;
            cur->next = node;
        }
        cout << "  [+] Inserted ID " << id << " (" << name << ") at index " << idx << "\n";
        return true;
    }

    // Searching
    Student* searchStudent(int id, bool print = true) const {
        int idx = hashFunction(id);
        Student* cur = table[idx];
        while (cur) {
            if (cur->id == id) {
                if (print)
                    cout << "  [?] Found at index " << idx << ": ID " << cur->id << ", "
                         << cur->name << ", " << cur->department << ", GPA " << cur->gpa << "\n";
                return cur;
            }
            cur = cur->next;
        }
        if (print) cout << "  [?] Student ID " << id << " not found.\n";
        return nullptr;
    }

    // Deletion
    bool deleteStudent(int id) {
        int idx = hashFunction(id);
        Student* cur = table[idx];
        Student* prev = nullptr;
        while (cur) {
            if (cur->id == id) {
                if (prev) prev->next = cur->next;
                else table[idx] = cur->next;
                delete cur;
                cout << "  [-] Deleted student ID " << id << " from index " << idx << "\n";
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        cout << "  [-] Student ID " << id << " not found. Nothing deleted.\n";
        return false;
    }

    // Updating
    bool updateStudent(int id, string name, string dept, double gpa) {
        Student* s = searchStudent(id, false);
        if (!s) { cout << "  [~] Student ID " << id << " not found. Nothing updated.\n"; return false; }
        s->name = name; s->department = dept; s->gpa = gpa;
        cout << "  [~] Updated student ID " << id << "\n";
        return true;
    }

    // Display every index with its linked list
    void display() const {
        cout << "\n  ---- Hash Table ----\n";
        for (int i = 0; i < SIZE; i++) {
            cout << "  [" << i << "] ";
            Student* cur = table[i];
            if (!cur) cout << "empty";
            while (cur) {
                cout << cur->id << "(" << cur->name << ")";
                if (cur->next) cout << " -> ";
                cur = cur->next;
            }
            cout << "\n";
        }
        cout << "  --------------------\n";
    }

    // Count students at each index + total
    void displayCounts() const {
        cout << "\n  ---- Students per Index ----\n";
        int total = 0;
        for (int i = 0; i < SIZE; i++) {
            int c = 0;
            for (Student* cur = table[i]; cur; cur = cur->next) c++;
            cout << "  Index " << i << ": " << c << "\n";
            total += c;
        }
        cout << "  Total students stored: " << total << "\n";
        cout << "  ----------------------------\n";
    }
};

int main() {
    HashTable ht;
    cout << "=== TASK 1: University Student Record Management ===\n";

    cout << "\n>> INSERTION\n";
    ht.insertStudent(105, "Ali Khan",     "CS",   3.4);
    ht.insertStudent(115, "Sara Ahmed",   "SE",   3.7);
    ht.insertStudent(125, "Usman Tariq",  "EE",   3.1);
    ht.insertStudent(135, "Hina Malik",   "CS",   3.9);
    ht.insertStudent(106, "Bilal Raza",   "CT",   3.2);
    ht.insertStudent(116, "Ayesha Noor",  "CE",   3.6);
    ht.insertStudent(126, "Zain Abbas",   "SE",   3.0);
    ht.display();
    ht.displayCounts();

    cout << "\n>> SEARCHING\n";
    ht.searchStudent(125);
    ht.searchStudent(999);

    cout << "\n>> UPDATING\n";
    ht.updateStudent(115, "Sara Ahmed", "CS", 3.8);
    ht.searchStudent(115);
    ht.display();

    cout << "\n>> DELETION\n";
    ht.deleteStudent(135);
    ht.deleteStudent(777);
    ht.display();
    ht.displayCounts();
    return 0;
}
