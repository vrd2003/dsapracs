#include <iostream>
using namespace std;

struct Queue {
    string names[50];
    int front, rear;

    void init() {
        front = 0;
        rear = -1;
    }

    bool isFull() {
        return rear == 49;
    }

    bool isEmpty() {
        return front > rear;
    }

    void enqueue(string name) {
        if (isFull()) {
            cout << "Cannot add more patients.\n";
            return;
        }
        names[++rear] = name;
        cout << "Patient " << name << " checked in.\n";
    }

    string dequeue() {
        if (isEmpty()) {
            return "";
        }
        return names[front++];
    }

    void display() {
        if (isEmpty()) {
            cout << "No patients in waiting list.\n";
            return;
        }
        cout << "\nCurrent Waiting List:\n";
        for (int i = front; i <= rear; i++) {
            cout << " - " << names[i] << endl;
        }
    }
};

int main() {
    Queue q;
    q.init();

    int choice;
    string name;

    while (true) {
        cout << "\n*** Medical Clinic Patient Management ***\n";
        cout << "1. Check-in Patient\n";
        cout << "2. Assign Patient to Doctor\n";
        cout << "3. Display Waiting Patients\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "Enter patient name: ";
                cin >> name;
                q.enqueue(name);
                break;

            case 2: {
                string assigned = q.dequeue();
                if (assigned == "") {
                    cout << "No patients to assign.\n";
                } else {
                    cout << "Patient " << assigned << " assigned to doctor.\n";
                }
                break;
            }

            case 3:
                q.display();
                break;

            case 4:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
