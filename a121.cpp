#include <iostream>
using namespace std;

#define SIZE 10

class HashTable {
private:
    int key[SIZE];
    int value[SIZE];
    bool occupied[SIZE];
    bool deletedFlag[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) {
            occupied[i] = false;
            deletedFlag[i] = false;
        }
    }

    int hash(int k) {
        return k % SIZE;
    }

    void insert(int k, int v) {
        int index = hash(k);

        for (int i = 0; i < SIZE; i++) {
            int probe = (index + i) % SIZE;

            // Insert at empty or deleted slot
            if (!occupied[probe] || deletedFlag[probe]) {
                key[probe] = k;
                value[probe] = v;
                occupied[probe] = true;
                deletedFlag[probe] = false;
                cout << "Inserted (" << k << "," << v << ") at index " << probe << endl;
                return;
            }
        }

        cout << "Hash Table Full! Cannot insert.\n";
    }

    void search(int k) {
        int index = hash(k);

        for (int i = 0; i < SIZE; i++) {
            int probe = (index + i) % SIZE;

            if (!occupied[probe] && !deletedFlag[probe]) {
                cout << "Key not found.\n";
                return;
            }

            if (occupied[probe] && key[probe] == k) {
                cout << "Found key " << k << " with value " << value[probe]
                     << " at index " << probe << endl;
                return;
            }
        }

        cout << "Key not found.\n";
    }

    void remove(int k) {
        int index = hash(k);

        for (int i = 0; i < SIZE; i++) {
            int probe = (index + i) % SIZE;

            if (!occupied[probe] && !deletedFlag[probe]) {
                cout << "Key not found.\n";
                return;
            }

            if (occupied[probe] && key[probe] == k) {
                occupied[probe] = false;
                deletedFlag[probe] = true;
                cout << "Key " << k << " deleted.\n";
                return;
            }
        }

        cout << "Key not found.\n";
    }

    void display() {
        cout << "\nHash Table (Linear Probing):\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << " -> ";
            if (occupied[i])
                cout << "(" << key[i] << "," << value[i] << ")";
            else if (deletedFlag[i])
                cout << "[DELETED]";
            else
                cout << "[EMPTY]";
            cout << endl;
        }
    }
};

int main() {
    HashTable ht;
    int choice, key, value;

    while (true) {
        cout << "\n*** MENU ***\n";
        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Delete\n";
        cout << "4. Display\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter key: ";
            cin >> key;
            cout << "Enter value: ";
            cin >> value;
            ht.insert(key, value);
            break;

        case 2:
            cout << "Enter key to search: ";
            cin >> key;
            ht.search(key);
            break;

        case 3:
            cout << "Enter key to delete: ";
            cin >> key;
            ht.remove(key);
            break;

        case 4:
            ht.display();
            break;

        case 5:
            cout << "Exiting...\n";
            return 0;

        default:
            cout << "Invalid choice! Try again.\n";
        }
    }
}
