#include <iostream>
#include <cstring>
using namespace std;

const int TABLE_SIZE = 10;

// Structure to store student record
struct Student {
    int roll;
    char name[30];
    char dept[30];
    bool occupied;    // to check if the slot contains valid data
    bool deleted;     // to mark deleted records (for successful probing)
};

// Initialize hash table
void init(Student T[]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        T[i].occupied = false;
        T[i].deleted = false;
        T[i].roll = -1;
        strcpy(T[i].name, " ");
        strcpy(T[i].dept, " ");
    }
}

// Hash function: Modulo method
int hashFunction(int key) {
    return key % TABLE_SIZE;
}

// Insert student record
void insertRecord(Student T[]) {
    int roll;
    char name[30], dept[30];

    cout << "\nEnter Roll No: ";
    cin >> roll;
    cout << "Enter Name: ";
    cin >> name;
    cout << "Enter Department: ";
    cin >> dept;

    int index = hashFunction(roll);

    // Linear probing
    int i = index;

    do {
        if (!T[i].occupied || T[i].deleted) {
            // Insert the record
            T[i].roll = roll;
            strcpy(T[i].name, name);
            strcpy(T[i].dept, dept);
            T[i].occupied = true;
            T[i].deleted = false;

            cout << "\nRecord inserted at index " << i << endl;
            return;
        }
        i = (i + 1) % TABLE_SIZE;
    } while (i != index);

    cout << "\nHash Table Full! Cannot insert record.\n";
}

// Search student
void searchRecord(Student T[]) {
    int roll;
    cout << "\nEnter Roll No to search: ";
    cin >> roll;

    int index = hashFunction(roll);

    int i = index;
    do {
        if (T[i].occupied && T[i].roll == roll) {
            cout << "\nRecord FOUND at index " << i << "\n";
            cout << "Roll : " << T[i].roll << endl;
            cout << "Name : " << T[i].name << endl;
            cout << "Dept : " << T[i].dept << endl;
            return;
        }

        if (!T[i].occupied && !T[i].deleted) {
            break;  // record does not exist
        }

        i = (i + 1) % TABLE_SIZE;
    } while (i != index);

    cout << "\nRecord NOT FOUND.\n";
}

// Delete student record
void deleteRecord(Student T[]) {
    int roll;
    cout << "\nEnter Roll No to delete: ";
    cin >> roll;

    int index = hashFunction(roll);
    int i = index;

    do {
        if (T[i].occupied && T[i].roll == roll) {
            // Mark record as deleted
            T[i].occupied = false;
            T[i].deleted = true;

            cout << "\nRecord Deleted Successfully from index " << i << endl;
            return;
        }

        if (!T[i].occupied && !T[i].deleted) {
            break;
        }

        i = (i + 1) % TABLE_SIZE;
    } while (i != index);

    cout << "\nRecord NOT FOUND.\n";
}

// Display all table entries
void display(Student T[]) {
    cout << "\n---------------- HASH TABLE ----------------\n";
    cout << "Index\tRoll\tName\tDept\tStatus\n";
    cout << "-------------------------------------------\n";

    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << i << "\t";

        if (T[i].occupied)
            cout << T[i].roll << "\t" << T[i].name << "\t" << T[i].dept << "\tACTIVE";
        else if (T[i].deleted)
            cout << "-\t--\t--\tDELETED";
        else
            cout << "-\t--\t--\tEMPTY";

        cout << endl;
    }
}

int main() {
    Student T[TABLE_SIZE];
    int ch;

    init(T);

    do {
        cout << "\n***** STUDENT DATABASE *****";
        cout << "\n1. Insert Record";
        cout << "\n2. Search Record";
        cout << "\n3. Delete Record";
        cout << "\n4. Display Table";
        cout << "\n5. Exit";
        cout << "\nEnter your choice: ";
        cin >> ch;

        switch (ch) {
            case 1: 
                insertRecord(T); 
                break;
            case 2: 
                searchRecord(T); 
                break;
            case 3: 
                deleteRecord(T); 
                break;
            case 4: 
                display(T); 
                break;
            case 5: 
                cout << "\nExiting...\n"; 
                break;
            default: 
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (ch != 5);

    return 0;
}
