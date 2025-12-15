#include <iostream>
using namespace std;

// Node structure for stack
struct Node {
    int price;
    Node* next;
};

// Stack class using Linked List
class StockStack {
private:
    Node* top;   // Pointer to top of stack

public:
    // Constructor
    StockStack() {
        top = NULL;
    }

    // Push new price
    void record(int price) {
        Node* temp = new Node;
        temp->price = price;
        temp->next = top;
        top = temp;
        cout << "Recorded price: " << price << endl;
    }

    // Pop the latest price
    int remove() {
        if (isEmpty()) {
            cout << "No prices to remove!\n";
            return -1;
        }
        Node* temp = top;
        int removedPrice = temp->price;
        top = top->next;
        delete temp;
        return removedPrice;
    }

    // Peek top price
    int latest() {
        if (isEmpty()) {
            cout << "No prices recorded!\n";
            return -1;
        }
        return top->price;
    }

    // Check if stack empty
    bool isEmpty() {
        return top == NULL;
    }
};

// Main Program
int main() {
    StockStack s;
    int choice, price;

    while (true) {
        cout << "\n*** Stock Price Tracker ***\n";
        cout << "1. Record price\n";
        cout << "2. Remove latest price\n";
        cout << "3. View latest price\n";
        cout << "4. Check if empty\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter price: ";
                cin >> price;
                s.record(price);
                break;

            case 2:
                price = s.remove();
                if (price != -1)
                    cout << "Removed price: " << price << endl;
                break;

            case 3:
                price = s.latest();
                if (price != -1)
                    cout << "Latest price: " << price << endl;
                break;

            case 4:
                if (s.isEmpty())
                    cout << "No prices recorded.\n";
                else
                    cout << "Prices are recorded.\n";
                break;

            case 5:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
