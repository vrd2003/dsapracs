#include <iostream>
#include <cstring>
using namespace std;

const int TABLE_SIZE = 10;   // You can change this if needed

struct Faculty {
    int id;          // Faculty ID (key)
    char name[30];
    char dept[30];
    int chain;       // index of next record in chain, -1 if none
};

// Initialize hash table
void initTable(Faculty ht[]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        ht[i].id = -1;           // -1 means EMPTY
        strcpy(ht[i].name, " ");
        strcpy(ht[i].dept, " ");
        ht[i].chain = -1;
    }
}

// Hash function: divide method
int hashFunction(int key) {
    return key % TABLE_SIZE;
}

// Find next free slot using linear probing
int getFreeIndex(Faculty ht[], int startIndex) {
    int i = (startIndex + 1) % TABLE_SIZE;
    while (i != startIndex) {
        if (ht[i].id == -1)  // empty slot
            return i;
        i = (i + 1) % TABLE_SIZE;
    }
    return -1; // table full
}

// Insert a faculty record (chaining without replacement)
void insertFaculty(Faculty ht[]) {
    int id;
    char name[30], dept[30];

    cout << "\nEnter Faculty ID (key): ";
    cin >> id;
    cout << "Enter Faculty Name: ";
    cin >> name;
    cout << "Enter Department: ";
    cin >> dept;

    int index = hashFunction(id);

    // Case 1: Home slot empty
    if (ht[index].id == -1) {
        ht[index].id = id;
        strcpy(ht[index].name, name);
        strcpy(ht[index].dept, dept);
        ht[index].chain = -1;
        cout << "\nRecord inserted at index " << index << endl;
        return;
    }

    // Case 2: Collision - chaining WITHOUT replacement
    cout << "\nCollision at index " << index << ". Using linear probing + chaining.\n";

    // Find free slot using linear probing
    int freeIndex = getFreeIndex(ht, index);
    if (freeIndex == -1) {
        cout << "\nHash table is FULL. Cannot insert record.\n";
        return;
    }

    // Insert at freeIndex
    ht[freeIndex].id = id;
    strcpy(ht[freeIndex].name, name);
    strcpy(ht[freeIndex].dept, dept);
    ht[freeIndex].chain = -1;

    // Now link it in the chain starting from home index
    int curr = index;

    // Move along the chain to find last node in this chain
    while (ht[curr].chain != -1) {
        curr = ht[curr].chain;
    }

    // Attach new node at the end of chain
    ht[curr].chain = freeIndex;

    cout << "Record inserted at index " << freeIndex << " and linked in chain starting at " << index << endl;
}

// Search a faculty by ID
void searchFaculty(Faculty ht[]) {
    int id;
    cout << "\nEnter Faculty ID to search: ";
    cin >> id;

    int index = hashFunction(id);

    if (ht[index].id == -1) {
        cout << "\nRecord NOT FOUND (home slot is empty).\n";
        return;
    }

    // Start searching from home index and its chain
    int curr = index;
    while (curr != -1) {
        if (ht[curr].id == id) {
            cout << "\nRecord FOUND at index " << curr << ":\n";
            cout << "ID      : " << ht[curr].id << endl;
            cout << "Name    : " << ht[curr].name << endl;
            cout << "Dept    : " << ht[curr].dept << endl;
            cout << "Chain   : " << ht[curr].chain << endl;
            return;
        }
        curr = ht[curr].chain;  // move along chain
    }

    cout << "\nRecord NOT FOUND in chain.\n";
}

// Display the hash table
void displayTable(Faculty ht[]) {
    cout << "\n---------------- HASH TABLE ----------------\n";
    cout << "Index\tID\tName\tDept\tChain\n";
    cout << "-------------------------------------------\n";

    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << i << "\t";
        if (ht[i].id != -1) {
            cout << ht[i].id << "\t" << ht[i].name << "\t"
                 << ht[i].dept << "\t" << ht[i].chain << endl;
        } else {
            cout << "-\t-\t-\t" << ht[i].chain << endl;
        }
    }
    cout << "-------------------------------------------\n";
}

int main() {
    Faculty ht[TABLE_SIZE];
    int choice;

    initTable(ht);

    do {
        cout << "\n**** FACULTY DATABASE (HASH TABLE) ****\n";
        cout << "1. Insert Faculty Record\n";
        cout << "2. Search Faculty by ID\n";
        cout << "3. Display Hash Table\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            insertFaculty(ht);
            break;
        case 2:
            searchFaculty(ht);
            break;
        case 3:
            displayTable(ht);
            break;
        case 4:
            cout << "\nExiting...\n";
            break;
        default:
            cout << "\nInvalid choice. Try again.\n";
        }
    } while (choice != 4);

    return 0;
}
