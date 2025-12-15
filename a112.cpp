#include <iostream>
#include <cstring>
using namespace std;

const int TABLE_SIZE = 10;

// Faculty structure
struct Faculty {
    int id;               // key
    char name[30];
    char dept[30];
    int chain;            // index of next element in chain
};

void init(Faculty T[]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        T[i].id = -1;
        strcpy(T[i].name, " ");
        strcpy(T[i].dept, " ");
        T[i].chain = -1;
    }
}

int hashFunction(int key) {
    return key % TABLE_SIZE;
}

// find next empty slot
int getFreeIndex(Faculty T[], int start) {
    int i = (start + 1) % TABLE_SIZE;
    while (i != start) {
        if (T[i].id == -1)
            return i;
        i = (i + 1) % TABLE_SIZE;
    }
    return -1;
}

void insertRecord(Faculty T[]) {
    int id;
    char name[30], dept[30];
    
    cout << "\nEnter Faculty ID: ";
    cin >> id;
    cout << "Enter Name: ";
    cin >> name;
    cout << "Enter Department: ";
    cin >> dept;

    int home = hashFunction(id);

    // Case 1: Empty home slot
    if (T[home].id == -1) {
        T[home].id = id;
        strcpy(T[home].name, name);
        strcpy(T[home].dept, dept);
        T[home].chain = -1;
        cout << "\nInserted at index " << home << endl;
        return;
    }

    // CASE 2: Collision occurs
    cout << "\nCollision occurred at index " << home << ".\n";

    int home2 = hashFunction(T[home].id);

    // CASE 2A: RECORD AT HOME DOES NOT BELONG HERE → REPLACE
    if (home2 != home) {
        cout << "Chaining with REPLACEMENT...\n";

        // Find free index for displaced record
        int freeIndex = getFreeIndex(T, home);
        if (freeIndex == -1) {
            cout << "\nTable Full! Cannot insert.\n";
            return;
        }

        // Displaced record stored first
        Faculty temp = T[home];

        // Replace with NEW RECORD
        T[home].id = id;
        strcpy(T[home].name, name);
        strcpy(T[home].dept, dept);

        // put old record at free index
        T[freeIndex] = temp;

        // Adjust chain links
        int curr = home2;
        while (T[curr].chain != home)
            curr = T[curr].chain;

        T[curr].chain = freeIndex;

        T[freeIndex].chain = temp.chain;

        cout << "Inserted new record at HOME index " << home << endl;
        cout << "Displaced record moved to index " << freeIndex << endl;
        return;
    }

    // CASE 2B: RECORD BELONGS HERE,  NORMAL INSERT WITH CHAIN
    cout << "Chaining WITHOUT replacement...\n";

    int freeIndex = getFreeIndex(T, home);
    if (freeIndex == -1) {
        cout << "\nTable Full! Cannot insert.\n";
        return;
    }

    // Insert new record at free index
    T[freeIndex].id = id;
    strcpy(T[freeIndex].name, name);
    strcpy(T[freeIndex].dept, dept);
    T[freeIndex].chain = -1;

    // Attach to chain
    int curr = home;
    while (T[curr].chain != -1)
        curr = T[curr].chain;

    T[curr].chain = freeIndex;

    cout << "Inserted at index " << freeIndex << " and linked to chain.\n";
}

void searchRecord(Faculty T[]) {
    int id;
    cout << "\nEnter Faculty ID to search: ";
    cin >> id;

    int home = hashFunction(id);
    int curr = home;

    while (curr != -1) {
        if (T[curr].id == id) {
            cout << "\nRecord FOUND at index " << curr << ":\n";
            cout << "ID   : " << T[curr].id << endl;
            cout << "Name : " << T[curr].name << endl;
            cout << "Dept : " << T[curr].dept << endl;
            return;
        }
        curr = T[curr].chain;
    }

    cout << "\nRecord NOT FOUND.\n";
}

void display(Faculty T[]) {
    cout << "\n---------------- HASH TABLE ----------------\n";
    cout << "Index\tID\tName\tDept\tChain\n";
    cout << "-------------------------------------------\n";
    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << i << "\t";
        if (T[i].id != -1)
            cout << T[i].id << "\t" << T[i].name << "\t" << T[i].dept << "\t" << T[i].chain << endl;
        else
            cout << "-\t-\t-\t" << T[i].chain << endl;
    }
}

int main() {
    Faculty T[TABLE_SIZE];
    init(T);
    int ch;

    do {
        cout << "\n***** FACULTY HASH TABLE *****\n";
        cout << "\n1. Insert";
        cout << "\n2. Search";
        cout << "\n3. Display";
        cout << "\n4. Exit\nEnter choice: ";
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
            case 4: cout << "Exiting...\n"; 
                break;
            default: cout << "Invalid choice!\n";
        }

    } while (ch != 4);

    return 0;
}
