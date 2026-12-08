// Task 4: Hospital Patient Record Management System
// Hash Table (size 10) + Separate Chaining (linked lists) + OOP concepts
// OOP used: classes, encapsulation (private data + getters/setters),
//           constructors/destructors, and composition (HashTable owns PatientNodes).
#include <iostream>
#include <string>
using namespace std;

// ---- Patient: holds the data (encapsulated) ----
class Patient {
    int id;
    string name;
    int age;
    string doctor;

public:
    Patient(int i, string n, int a, string d) : id(i), name(n), age(a), doctor(d) {}

    int getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    string getDoctor() const { return doctor; }

    void setInfo(string n, int a, string d) { name = n; age = a; doctor = d; }

    void print() const {
        cout << "ID " << id << ", " << name << ", Age " << age << ", Dr. " << doctor;
    }
};

// ---- PatientNode: one link in a chain ----
class PatientNode {
public:
    Patient data;
    PatientNode* next;
    PatientNode(const Patient& p) : data(p), next(nullptr) {}
};

// ---- HospitalHashTable: manages everything ----
class HospitalHashTable {
    static const int SIZE = 10;
    PatientNode* table[SIZE];

    int hashFunction(int id) const { return id % SIZE; }

public:
    HospitalHashTable() { for (int i = 0; i < SIZE; i++) table[i] = nullptr; }

    ~HospitalHashTable() {
        for (int i = 0; i < SIZE; i++) {
            PatientNode* cur = table[i];
            while (cur) { PatientNode* t = cur; cur = cur->next; delete t; }
        }
    }

    bool insertPatient(int id, string name, int age, string doctor) {
        if (findNode(id)) {
            cout << "  [!] Patient ID " << id << " already exists. Insert cancelled.\n";
            return false;
        }
        int idx = hashFunction(id);
        PatientNode* node = new PatientNode(Patient(id, name, age, doctor));
        if (!table[idx]) table[idx] = node;
        else {
            PatientNode* cur = table[idx];
            while (cur->next) cur = cur->next;
            cur->next = node;
        }
        cout << "  [+] Inserted Patient ID " << id << " (" << name << ") at index " << idx << "\n";
        return true;
    }

    bool searchPatient(int id) const {
        PatientNode* n = findNode(id);
        if (!n) { cout << "  [?] Patient ID " << id << " not found.\n"; return false; }
        cout << "  [?] Found at index " << hashFunction(id) << ": ";
        n->data.print();
        cout << "\n";
        return true;
    }

    bool deletePatient(int id) {
        int idx = hashFunction(id);
        PatientNode* cur = table[idx];
        PatientNode* prev = nullptr;
        while (cur) {
            if (cur->data.getId() == id) {
                if (prev) prev->next = cur->next;
                else table[idx] = cur->next;
                delete cur;
                cout << "  [-] Deleted Patient ID " << id << " from index " << idx << "\n";
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        cout << "  [-] Patient ID " << id << " not found. Nothing deleted.\n";
        return false;
    }

    bool updatePatient(int id, string name, int age, string doctor) {
        PatientNode* n = findNode(id);
        if (!n) { cout << "  [~] Patient ID " << id << " not found. Nothing updated.\n"; return false; }
        n->data.setInfo(name, age, doctor);
        cout << "  [~] Updated Patient ID " << id << "\n";
        return true;
    }

    // Display all patient records
    void displayAllPatients() const {
        cout << "\n  ---- All Patient Records ----\n";
        bool any = false;
        for (int i = 0; i < SIZE; i++)
            for (PatientNode* cur = table[i]; cur; cur = cur->next) {
                cout << "  "; cur->data.print(); cout << "  (index " << i << ")\n";
                any = true;
            }
        if (!any) cout << "  (no records)\n";
        cout << "  -----------------------------\n";
    }

    // Display the hash table layout
    void displayTable() const {
        cout << "\n  ---- Hash Table ----\n";
        for (int i = 0; i < SIZE; i++) {
            cout << "  [" << i << "] ";
            PatientNode* cur = table[i];
            if (!cur) cout << "empty";
            while (cur) {
                cout << cur->data.getId() << "(" << cur->data.getName() << ")";
                if (cur->next) cout << " -> ";
                cur = cur->next;
            }
            cout << "\n";
        }
        cout << "  --------------------\n";
    }

private:
    PatientNode* findNode(int id) const {
        for (PatientNode* cur = table[hashFunction(id)]; cur; cur = cur->next)
            if (cur->data.getId() == id) return cur;
        return nullptr;
    }
};

int main() {
    HospitalHashTable ht;
    cout << "=== TASK 4: Hospital Patient Record Management ===\n";

    cout << "\n>> INSERTION\n";
    ht.insertPatient(401, "Imran Shah",   45, "Qureshi");
    ht.insertPatient(411, "Nadia Hussain", 32, "Siddiqui");
    ht.insertPatient(421, "Kamran Butt",  60, "Qureshi");
    ht.insertPatient(402, "Rabia Anwar",  28, "Hashmi");
    ht.insertPatient(412, "Tariq Mehmood", 51, "Siddiqui");
    ht.insertPatient(422, "Zoya Farhan",  19, "Hashmi");
    ht.insertPatient(403, "Danish Ali",   37, "Qureshi");
    ht.displayTable();
    ht.displayAllPatients();

    cout << "\n>> SEARCHING\n";
    ht.searchPatient(421);
    ht.searchPatient(999);

    cout << "\n>> UPDATING\n";
    ht.updatePatient(412, "Tariq Mehmood", 52, "Hashmi");
    ht.searchPatient(412);
    ht.displayTable();

    cout << "\n>> DELETION\n";
    ht.deletePatient(411);
    ht.deletePatient(555);
    ht.displayTable();
    ht.displayAllPatients();
    return 0;
}
