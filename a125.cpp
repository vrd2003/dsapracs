#include <iostream>
using namespace std;

#define SIZE 10   // Hash table size

// Structure for faculty record
class Faculty {
public:
    int id;
    char name[30];
    char dept[30];
    bool occupied;
    bool deletedFlag;

    Faculty() {
        occupied = false;
        deletedFlag = false;
    }
};

class HashTable {
private:
    Faculty table[SIZE];

public:
    int hashFunction(int id) {
        return id % SIZE;   // MOD as hash function
    }

    // Insert a faculty record
    void insert(int id, char name[], char dept[]) {
        int index = hashFunction(id);

        for (int i = 0; i < SIZE; i++) {
            int probe = (index + i) % SIZE;

            // Found empty or deleted slot
            if (!table[probe].occupied || table[probe].deletedFlag) {
                table[probe].id = id;

                int j = 0;
                while (name[j] != '\0') { 
                    table[probe].name[j] = name[j]; j++; 
                }
                table[probe].name[j] = '\0';

                j = 0;
                while (dept[j] != '\0') { 
                    table[probe].dept[j] = dept[j]; j++; 
                }
                table[probe].dept[j] = '\0';

                table[probe].occupied = true;
                table[probe].deletedFlag = false;

                cout << "Faculty inserted at index " << probe << endl;
                return;
            }
        }

        cout << "Hash table full. Cannot insert.\n";
    }

    // Search a faculty record by ID
    void search(int id) {
        int index = hashFunction(id);

        for (int i = 0; i < SIZE; i++) {
            int probe = (index + i) % SIZE;

            if (!table[probe].occupied && !table[probe].deletedFlag) {
                cout << "Faculty ID not found.\n";
                return;
            }

            if (table[probe].occupied && table[probe].id == id) {
                cout << "\n*** Faculty Found ***\n";
                cout << "ID        : " << table[probe].id << endl;
                cout << "Name      : " << table[probe].name << endl;
                cout << "Department: " << table[probe].dept << endl;
                return;
            }
        }

        cout << "Faculty ID not found.\n";
    }

    // Display all faculty records
    void display() {
        cout << "\n*** Faculty Hash Table (Linear Probing) ***\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << " -> ";
            if (table[i].occupied) {
                cout << "[ID: " << table[i].id
                     << ", Name: " << table[i].name
                     << ", Dept: " << table[i].dept << "]";
            } else if (table[i].deletedFlag) {
                cout << "[DELETED]";
            } else {
                cout << "[EMPTY]";
            }
            cout << endl;
        }
    }
};

int main() {
    HashTable ht;
    int choice, id;
    char name[30], dept[30];

    while (true) {
        cout << "\n*** MENU ***\n";
        cout << "1. Insert Faculty\n";
        cout << "2. Search Faculty\n";
        cout << "3. Display All\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Faculty ID: ";
            cin >> id;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Department: ";
            cin >> dept;
            ht.insert(id, name, dept);
            break;

        case 2:
            cout << "Enter Faculty ID to Search: ";
            cin >> id;
            ht.search(id);
            break;

        case 3:
            ht.display();
            break;

        case 4:
            cout << "Exiting...\n";
            return 0;

        default:
            cout << "Invalid choice. Try again.\n";
        }
    }
}
