#include <iostream>
using namespace std;

#define SIZE 10   // Hash table size

// Node structure for linked list
class Node {
public:
    int key, value;
    Node* next;

    Node(int k, int v) {
        key = k;
        value = v;
        next = NULL;
    }
};

class HashTable {
private:
    Node* table[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    int hash(int k) {
        return k % SIZE;
    }

    void insert(int k, int v) {
        int index = hash(k);
        Node* newNode = new Node(k, v);

        // Insert at beginning of linked list
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Inserted (" << k << "," << v << ") at index " << index << endl;
    }

    void search(int k) {
        int index = hash(k);
        Node* temp = table[index];

        while (temp != NULL) {
            if (temp->key == k) {
                cout << "Found key " << k << " with value " << temp->value<< " at index " << index << endl;
                return;
            }
            temp = temp->next;
        }

        cout << "Key not found.\n";
    }

    void remove(int k) {
        int index = hash(k);

        Node* temp = table[index];
        Node* prev = NULL;

        while (temp != NULL) {
            if (temp->key == k) {
                if (prev == NULL)
                    table[index] = temp->next; // remove first node
                else
                    prev->next = temp->next;

                delete temp;
                cout << "Key " << k << " deleted.\n";
                return;
            }
            prev = temp;
            temp = temp->next;
        }

        cout << "Key not found.\n";
    }

    void display() {
        cout << "\nHash Table (Separate Chaining):\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << " -> ";
            Node* temp = table[i];

            if (!temp) {
                cout << "EMPTY";
            } else {
                while (temp != NULL) {
                    cout << "(" << temp->key << "," << temp->value << ") -> ";
                    temp = temp->next;
                }
                cout << "NULL";
            }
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
