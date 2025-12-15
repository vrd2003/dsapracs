#include <iostream>
using namespace std;

// Node structure for each customer call
struct Node {
    string callName;
    Node* next;
};

// Linked List Queue
struct Queue {
    Node* front;
    Node* rear;

    void init() {
        front = rear = NULL;
    }

    // Enqueue a new call
    void enqueue(string name) {
        Node* temp = new Node;
        temp->callName = name;
        temp->next = NULL;

        if (rear == NULL) {   // first call
            front = rear = temp;
        } else {
            rear->next = temp;
            rear = temp;
        }

        cout << "Call from '" << name << "' added to queue.\n";
    }

    // Dequeue call for agent
    void dequeue() {
        if (front == NULL) {
            cout << "No calls waiting. System is idle.\n";
            return;
        }

        Node* temp = front;
        cout << "Serving call: " << temp->callName << endl;

        front = front->next;
        if (front == NULL)
            rear = NULL;

        delete temp;
    }

    // Display all waiting calls
    void display() {
        if (front == NULL) {
            cout << "No calls in queue.\n";
            return;
        }

        cout << "Calls in waiting queue:\n";
        Node* p = front;
        while (p != NULL) {
            cout << " - " << p->callName << endl;
            p = p->next;
        }
    }
};

int main() {
    Queue q;
    q.init();

    int choice;
    string name;

    while (true) {
        cout << "\n===== Call Center Queue Menu =====\n";
        cout << "1. Enqueue New Customer Call\n";
        cout << "2. Serve Next Customer Call\n";
        cout << "3. Display Waiting Calls\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Caller's Name: ";
                cin >> name;
                q.enqueue(name);
                break;

            case 2:
                q.dequeue();
                break;

            case 3:
                q.display();
                break;

            case 4:
                cout << "Exiting system...\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
