#include <iostream>
using namespace std;

#define SIZE 10   // Hash table size

// Structure for student record
class Student {
public:
    int roll;
    char name[30];
    float marks;
};

// Node for linked list
class Node {
public:
    Student data;
    Node* next;

    Node(int r, const char n[], float m) {
        data.roll = r;

        int i = 0;
        while (n[i] != '\0') {   // copy name
            data.name[i] = n[i];
            i++;
        }
        data.name[i] = '\0';

        data.marks = m;
        next = NULL;
    }
};

// Hash table class using separate chaining
class HashTable {
private:
    Node* table[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    int hash(int roll) {
        return roll % SIZE;
    }

    void insert(int roll, char name[], float marks) {
        int index = hash(roll);
        Node* newNode = new Node(roll, name, marks);

        // Insert at beginning of linked list
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Student inserted at index " << index << endl;
    }

    void search(int roll) {
        int index = hash(roll);
        Node* temp = table[index];

        while (temp != NULL) {
            if (temp->data.roll == roll) {
                cout << "\n*** Student Found ***\n";
                cout << "Roll Number : " << temp->data.roll << endl;
                cout << "Name        : " << temp->data.name << endl;
                cout << "Marks       : " << temp->data.marks << endl;
                return;
            }
            temp = temp->next;
        }

        cout << "Student not found.\n";
    }

    void display() {
        cout << "\n*** Hash Table (Student Records) ***\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << " -> ";
            Node* temp = table[i];

            if (!temp) {
                cout << "EMPTY";
            } else {
                while (temp != NULL) {
                    cout << "[Roll: " << temp->data.roll
                         << ", Name: " << temp->data.name
                         << ", Marks: " << temp->data.marks
                         << "] -> ";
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
    int choice, roll;
    char name[30];
    float marks;

    while (true) {
        cout << "\n*** MENU ***\n";
        cout << "1. Insert Student\n";
        cout << "2. Search Student\n";
        cout << "3. Display All\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Roll Number: ";
            cin >> roll;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Marks: ";
            cin >> marks;
            ht.insert(roll, name, marks);
            break;

        case 2:
            cout << "Enter Roll Number to Search: ";
            cin >> roll;
            ht.search(roll);
            break;

        case 3:
            ht.display();
            break;

        case 4:
            cout << "Exiting...\n";
            return 0;

        default:
            cout << "Invalid choice! Try again.\n";
        }
    }
}
