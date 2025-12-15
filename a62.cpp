#include <iostream>
using namespace std;

struct CircularQueue {
    int orders[50];
    int front, rear, size;

    void init(int n) {
        front = -1;
        rear = -1;
        size = n;
    }

    bool isFull() {
        return (front == (rear + 1) % size);
    }

    bool isEmpty() {
        return (front == -1 && rear == -1);
    }

    void placeOrder(int orderNo) {
        if (isFull()) {
            cout << "Order limit reached! Cannot take more orders.\n";
            return;
        }

        if (isEmpty()) {
            front = rear = 0;
        } else {
            rear = (rear + 1) % size;
        }

        orders[rear] = orderNo;
        cout << "Order " << orderNo << " placed successfully.\n";
    }

    void serveOrder() {
        if (isEmpty()) {
            cout << "No orders to serve.\n";
            return;
        }

        int served = orders[front];

        if (front == rear) {
            front = rear = -1; // queue becomes empty
        } else {
            front = (front + 1) % size;
        }

        cout << "Order " << served << " served.\n";
    }

    void display() {
        if (isEmpty()) {
            cout << "No pending orders.\n";
            return;
        }

        cout << "\nPending Orders:\n";

        int i = front;
        while (true) {
            cout << orders[i] << "  ";
            if (i == rear) break;
            i = (i + 1) % size;
        }
        cout << endl;
    }
};

int main() {
    CircularQueue q;
    int n;

    cout << "Enter maximum number of orders: ";
    cin >> n;

    q.init(n);

    int choice, orderNo;

    while (true) {
        cout << "\n***** Pizza Parlour Ordering System *****\n";
        cout << "1. Place Order\n";
        cout << "2. Serve Order\n";
        cout << "3. Display Pending Orders\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Order Number: ";
                cin >> orderNo;
                q.placeOrder(orderNo);
                break;

            case 2:
                q.serveOrder();
                break;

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
