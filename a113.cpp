#include <iostream>
#include <cstring>
using namespace std;

const int TABLE_SIZE = 10;

struct Employee {
    int id;               
    char name[30];
    char dept[30];
};

// Initialize table
void init(Employee T[]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        T[i].id = -1;
        strcpy(T[i].name, " ");
        strcpy(T[i].dept, " ");
    }
}

int midSquareHash(int key) {
    long long sq = (long long)key * key;   
    int mid = (sq / 10) % 100;             
    return mid % TABLE_SIZE;               
}

// Linear probing to find next free slot
int linearProbe(Employee T[], int index) {
    int i = (index + 1) % TABLE_SIZE;
    while (i != index) {
        if (T[i].id == -1)
            return i;
        i = (i + 1) % TABLE_SIZE;
    }
    return -1;  // table full
}

// Insert employee record
void insertRecord(Employee T[]) {
    int id;
    char name[30], dept[30];

    cout << "\nEnter Employee ID: ";
    cin >> id;
    cout << "Enter Name: ";
    cin >> name;
    cout << "Enter Department: ";
    cin >> dept;

    int index = midSquareHash(id);

    // Case 1: empty slot
    if (T[index].id == -1) {
        T[index].id = id;
        strcpy(T[index].name, name);
        strcpy(T[index].dept, dept);
        cout << "\nInserted at index " << index << endl;
        return;
    }

    // Case 2: Collision - linear probing
    cout << "\nCollision at index " << index << ". Using linear probing.\n";

    int newIndex = linearProbe(T, index);
    if (newIndex == -1) {
        cout << "Hash table full. Cannot insert.\n";
        return;
    }

    T[newIndex].id = id;
    strcpy(T[newIndex].name, name);
    strcpy(T[newIndex].dept, dept);

    cout << "Inserted at index " << newIndex << endl;
}

// Search for an employee
void searchRecord(Employee T[]) {
    int id;
    cout << "\nEnter Employee ID to search: ";
    cin >> id;

    int index = midSquareHash(id);

    // Search home and linearly probe
    int i = index;

    while (true) {
        if (T[i].id == id) {
            cout << "\nRecord FOUND at index " << i << ":\n";
            cout << "ID   : " << T[i].id << endl;
            cout << "Name : " << T[i].name << endl;
            cout << "Dept : " << T[i].dept << endl;
            return;
        }

        if (T[i].id == -1) {
            cout << "\nRecord NOT FOUND.\n";
            return;
        }

        i = (i + 1) % TABLE_SIZE;
        if (i == index) {
            cout << "\nRecord NOT FOUND.\n";
            return;
        }
    }
}

// Display table
void display(Employee T[]) {
    cout << "\n---------------- HASH TABLE ----------------\n";
    cout << "Index\tID\tName\tDept\n";
    cout << "-------------------------------------------\n";

    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << i << "\t";
        if (T[i].id != -1)
            cout << T[i].id << "\t" << T[i].name << "\t" << T[i].dept << endl;
        else
            cout << "-\t-\t-" << endl;
    }
}

int main() {
    Employee T[TABLE_SIZE];
    int ch;

    init(T);

    do {
        cout << "\n****** EMPLOYEE TABLE ******";
        cout << "\n1. Insert Record";
        cout << "\n2. Search Record";
        cout << "\n3. Display Table";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        switch (ch) {
            case 1: 
                insertRecord(T); 
                break;
            case 2: 
                searchRecord(T); 
                break;
            case 3: 
                display(T); 
                break;
            case 4: 
                cout << "Exiting...\n"; 
                break;
            default: 
                cout << "Invalid choice!\n";
        }
    } while (ch != 4);

    return 0;
}
