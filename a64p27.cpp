#include <iostream>
using namespace std;

struct TwoQueues {
    int arr[50];
    int front1, rear1;   // Queue 1
    int front2, rear2;   // Queue 2 
    int size;

    void init(int n) {
        size = n;
        front1 = 0;
        rear1 = -1;

        front2 = n - 1;
        rear2 = n;   // Points from right side
    }

    bool isFull() {
        return (rear1 + 1 == rear2); 
    }

    bool isEmpty1() {
        return (front1 > rear1);
    }

    bool isEmpty2() {
        return (front2 < rear2);
    }

    // Add element to Queue 1 
    void enqueue1(int x) {
        if (isFull()) {
            cout << "Queues are full! Cannot insert.\n";
            return;
        }
        arr[++rear1] = x;
        cout << "Inserted " << x << " into Queue 1.\n";
    }

    // Add element to Queue 2 
    void enqueue2(int x) {
        if (isFull()) {
            cout << "Queues are full! Cannot insert.\n";
            return;
        }
        arr[--rear2] = x;
        cout << "Inserted " << x << " into Queue 2.\n";
    }

    // Delete from Queue 1
    void dequeue1() {
        if (isEmpty1()) {
            cout << "Queue 1 is empty!\n";
            return;
        }
        cout << "Deleted " << arr[front1++] << " from Queue 1.\n";
    }

    // Delete from Queue 2
    void dequeue2() {
        if (isEmpty2()) {
            cout << "Queue 2 is empty!\n";
            return;
        }
        cout << "Deleted " << arr[front2--] << " from Queue 2.\n";
    }

    // Display Queue 1
    void display1() {
        if (isEmpty1()) {
            cout << "Queue 1 is empty.\n";
            return;
        }
        cout << "Queue 1: ";
        for (int i = front1; i <= rear1; i++)
            cout << arr[i] << " ";
        cout << endl;
    }

    // Display Queue 2
    void display2() {
        if (isEmpty2()) {
            cout << "Queue 2 is empty.\n";
            return;
        }
        cout << "Queue 2: ";
        for (int i = front2; i >= rear2; i--)
            cout << arr[i] << " ";
        cout << endl;
    }
};

int main() {
    TwoQueues tq;
    int n;

    cout << "Enter array size for two queues: ";
    cin >> n;

    tq.init(n);

    int choice, val;

    while (true) {
        cout << "\n====== Multiple Queue Menu ======\n";
        cout << "1. Add to Queue 1\n";
        cout << "2. Add to Queue 2\n";
        cout << "3. Delete from Queue 1\n";
        cout << "4. Delete from Queue 2\n";
        cout << "5. Display Queue 1\n";
        cout << "6. Display Queue 2\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                tq.enqueue1(val);
                break;

            case 2:
                cout << "Enter value: ";
                cin >> val;
                tq.enqueue2(val);
                break;

            case 3:
                tq.dequeue1();
                break;

            case 4:
                tq.dequeue2();
                break;

            case 5:
                tq.display1();
                break;

            case 6:
                tq.display2();
                break;

            case 7:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
