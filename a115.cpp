#include <iostream>
#include <vector>
#include <list>
using namespace std;

struct Student {
    int roll;
    string name;
    string company;
    double package;
    string status;
};

class HashTable {
private:
    int size;
    int count;
    vector<list<Student>> table;

public:
    HashTable(int s = 10) {
        size = s;
        count = 0;
        table.resize(size);
    }

    // Hash functions
    int hashMOD(int key) { return key % size; }

    int hashMidSquare(int key) {
        long long sq = 1LL * key * key;
        sq = (sq / 10) % 1000;
        return sq % size;
    }

    int hashFolding(int key) {
        int sum = 0;
        while (key > 0) {
            sum += key % 100;
            key /= 100;
        }
        return sum % size;
    }

    // Choose best hash dynamically
    int getHash(int key) {
        return (hashMOD(key) + hashMidSquare(key) + hashFolding(key)) % size;
    }

    // insert record
    void insertRecord(Student s) {
        int index = getHash(s.roll);
        table[index].push_back(s);
        count++;

        if (loadFactor() > 0.75) {
            rehash();
        }
    }

    // Search record
    bool searchRecord(int roll, Student &result) {
        int index = getHash(roll);

        for (auto &s : table[index]) {
            if (s.roll == roll) {
                result = s;
                return true;
            }
        }
        return false;
    }

    // delete record
    bool deleteRecord(int roll) {
        int index = getHash(roll);
        for (auto it = table[index].begin(); it != table[index].end(); it++) {
            if (it->roll == roll) {
                table[index].erase(it);
                return true;
            }
        }
        return false;
    }

    // Load factor
    double loadFactor() {
        return (double)count / size;
    }

    // Rehash function
    void rehash() {
        cout << "\nRehashing... expanding table\n";

        vector<list<Student>> oldTable = table;
        size *= 2;
        count = 0;
        table.clear();
        table.resize(size);

        for (auto &bucket : oldTable) {
            for (auto &s : bucket) {
                insertRecord(s);
            }
        }
    }

    // Dispaly function 
    void display() {
        cout << "\n*** Placement Records ***\n";
        for (int i = 0; i < size; i++) {
            cout << "[" << i << "] : ";
            for (auto &s : table[i]) {
                cout << s.roll << "-" << s.name << " | ";
            }
            cout << endl;
        }
    }
};

//Main Program
int main() {
    HashTable ht(10);
    int choice;

    while (true) {
        cout << "\n******** SMART PLACEMENT PORTAL ********";
        cout << "\n1. Add Student Record";
        cout << "\n2. Search Student";
        cout << "\n3. Delete Student Record";
        cout << "\n4. Display Hash Table";
        cout << "\n5. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            Student s;
            cout << "Enter Roll: "; cin >> s.roll;
            cout << "Enter Name: "; cin >> s.name;
            cout << "Enter Company: "; cin >> s.company;
            cout << "Enter Package: "; cin >> s.package;
            cout << "Enter Status: "; cin >> s.status;
            ht.insertRecord(s);
        }
        else if (choice == 2) {
            int roll;
            cout << "Enter roll: ";
            cin >> roll;
            Student s;
            if (ht.searchRecord(roll, s)) {
                cout << "\nRecord Found:\n";
                cout << "Name: " << s.name << "\nCompany: " << s.company;
                cout << "\nPackage: " << s.package << "\nStatus: " << s.status << endl;
            }
            else {
                cout << "Record not found.\n";
            }
        }
        else if (choice == 3) {
            int roll;
            cout << "Enter roll to delete: ";
            cin >> roll;
            if (ht.deleteRecord(roll)) {
                cout << "Deleted successfully.\n";
            }
            else {
                cout << "Record not found.\n";
            }
        }
        else if (choice == 4) {
            ht.display();
        }
        else {
            break;
        }
    }

    return 0;
}
