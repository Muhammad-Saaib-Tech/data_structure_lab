// Task 3: Employee Record Management System
// Hash Table (size 10) + Separate Chaining (linked lists)
#include <iostream>
#include <string>
using namespace std;

struct Employee {
    int id;
    string name;
    double salary;
    Employee* next;
    Employee(int i, string n, double s) : id(i), name(n), salary(s), next(nullptr) {}
};

class HashTable {
    static const int SIZE = 10;
    Employee* table[SIZE];

    int hashFunction(int id) const { return id % SIZE; }

public:
    HashTable() { for (int i = 0; i < SIZE; i++) table[i] = nullptr; }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            Employee* cur = table[i];
            while (cur) { Employee* t = cur; cur = cur->next; delete t; }
        }
    }

    bool insertEmployee(int id, string name, double salary) {
        if (searchEmployee(id, false)) {
            cout << "  [!] Employee ID " << id << " already exists. Insert cancelled.\n";
            return false;
        }
        int idx = hashFunction(id);
        Employee* node = new Employee(id, name, salary);
        if (!table[idx]) table[idx] = node;
        else {
            Employee* cur = table[idx];
            while (cur->next) cur = cur->next;
            cur->next = node;
        }
        cout << "  [+] Inserted Employee ID " << id << " (" << name << ") at index " << idx << "\n";
        return true;
    }

    Employee* searchEmployee(int id, bool print = true) const {
        int idx = hashFunction(id);
        for (Employee* cur = table[idx]; cur; cur = cur->next) {
            if (cur->id == id) {
                if (print)
                    cout << "  [?] Found at index " << idx << ": ID " << cur->id << ", "
                         << cur->name << ", Salary " << cur->salary << "\n";
                return cur;
            }
        }
        if (print) cout << "  [?] Employee ID " << id << " not found.\n";
        return nullptr;
    }

    bool deleteEmployee(int id) {
        int idx = hashFunction(id);
        Employee* cur = table[idx];
        Employee* prev = nullptr;
        while (cur) {
            if (cur->id == id) {
                if (prev) prev->next = cur->next;
                else table[idx] = cur->next;
                delete cur;
                cout << "  [-] Deleted Employee ID " << id << " from index " << idx << "\n";
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        cout << "  [-] Employee ID " << id << " not found. Nothing deleted.\n";
        return false;
    }

    bool updateEmployee(int id, string name, double salary) {
        Employee* e = searchEmployee(id, false);
        if (!e) { cout << "  [~] Employee ID " << id << " not found. Nothing updated.\n"; return false; }
        e->name = name; e->salary = salary;
        cout << "  [~] Updated Employee ID " << id << "\n";
        return true;
    }

    // Display all employee records (full details) and the table layout
    void displayAllRecords() const {
        cout << "\n  ---- All Employee Records ----\n";
        bool any = false;
        for (int i = 0; i < SIZE; i++)
            for (Employee* cur = table[i]; cur; cur = cur->next) {
                cout << "  ID " << cur->id << " | " << cur->name << " | Salary " << cur->salary
                     << " | index " << i << "\n";
                any = true;
            }
        if (!any) cout << "  (no records)\n";
        cout << "  ------------------------------\n";
    }

    void display() const {
        cout << "\n  ---- Hash Table ----\n";
        for (int i = 0; i < SIZE; i++) {
            cout << "  [" << i << "] ";
            Employee* cur = table[i];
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
};

int main() {
    HashTable ht;
    cout << "=== TASK 3: Employee Record Management ===\n";

    cout << "\n>> INSERTION\n";
    ht.insertEmployee(301, "Ahmed Raza",   85000);
    ht.insertEmployee(311, "Fatima Zahra", 92000);
    ht.insertEmployee(321, "Hassan Ali",   78000);
    ht.insertEmployee(302, "Maryam Khan",  99000);
    ht.insertEmployee(312, "Omar Farooq",  67000);
    ht.insertEmployee(322, "Sana Iqbal",   88000);
    ht.display();
    ht.displayAllRecords();

    cout << "\n>> SEARCHING\n";
    ht.searchEmployee(321);
    ht.searchEmployee(999);

    cout << "\n>> UPDATING\n";
    ht.updateEmployee(312, "Omar Farooq", 75000);
    ht.searchEmployee(312);
    ht.display();

    cout << "\n>> DELETION\n";
    ht.deleteEmployee(311);
    ht.deleteEmployee(555);
    ht.display();
    ht.displayAllRecords();
    return 0;
}
