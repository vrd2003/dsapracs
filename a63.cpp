#include <iostream>
using namespace std;

struct Queue {
    string names[50];
    int front, rear;

    void init() {
        front = 0;
        rear = -1;
    }

    bool isEmpty() {
        return front > rear;
    }

    bool isFull() {
        return rear == 49;
    }

    void addPassenger(string name) {
        if (isFull()) {
            cout << "Cannot add more passengers.\n";
            return;
        }
        names[++rear] = name;
        cout << "Passenger " << name << " added to queue.\n";
    }

    void showFront() {
        if (isEmpty()) {
            cout << "No passengers in queue.\n";
            return;
        }
        cout << "Passenger at front: " << names[front] << endl;
    }

    void removeFront() {
        if (isEmpty()) {
            cout << "No passengers to remove.\n";
            return;
        }
        cout << "Passenger " << names[front] << " removed.\n";
        front++;
    }

    int countPassengers() {
        if (isEmpty()) return 0;
        return (rear - front + 1);
    }
};

int main() {
    Queue q;
    q.init();

    int choice;
    string name;

    while (true) {
        cout << "\n*** Passenger Queue System ***\n";
        cout << "1. Add Passenger\n";
        cout << "2. Show Passenger at Front\n";
        cout << "3. Remove Passenger at Front\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter passenger name: ";
                cin >> name;
                q.addPassenger(name);
                break;

            case 2:
                q.showFront();
                break;

            case 3:
                q.removeFront();
                break;

            case 4:
                cout << "\nNumber of passengers left in queue: "
                     << q.countPassengers() << endl;
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
