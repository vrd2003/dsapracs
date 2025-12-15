#include <iostream>
using namespace std;

class MultiStack {
    int arr[100];       // main array
    int top[10];        // top index of each stack
    int nStacks;        // number of stacks
    int stackSize;      // size of each stack

public:
    MultiStack(int ns, int totalSize) {
        nStacks = ns;
        stackSize = totalSize / ns;

        // initialize all tops to -1 meaning stack is empty
        for (int i = 0; i < nStacks; i++) {
            top[i] = -1;
        }
    }

    // Push into stack k 
    void push(int k, int value) {
        if (top[k] == stackSize - 1) {
            cout << "Stack " << k << " Overflow!\n";
            return;
        }

        // Calculate real index in array
        int index = k * stackSize + (++top[k]);
        arr[index] = value;
        cout << "Pushed " << value << " to Stack " << k << endl;
    }

    // Pop from stack k
    void pop(int k) {
        if (top[k] == -1) {
            cout << "Stack " << k << " Underflow!\n";
            return;
        }

        int index = k * stackSize + top[k]--;
        cout << "Popped " << arr[index] << " from Stack " << k << endl;
    }

    // Display stack k
    void display(int k) {
        if (top[k] == -1) {
            cout << "Stack " << k << " is EMPTY.\n";
            return;
        }

        cout << "Stack " << k << ": ";
        for (int i = 0; i <= top[k]; i++) {
            int index = k * stackSize + i;
            cout << arr[index] << " ";
        }
        cout << endl;
    }

    // Display all stacks
    void displayAll() {
        for (int k = 0; k < nStacks; k++) {
            cout << "Stack " << k << ": ";
            if (top[k] == -1) {
                cout << "EMPTY\n";
            } else {
                for (int i = 0; i <= top[k]; i++) {
                    int index = k * stackSize + i;
                    cout << arr[index] << " ";
                }
                cout << endl;
            }
        }
    }
};

int main() {
    int n;
    cout << "Enter number of stacks: ";
    cin >> n;

    MultiStack ms(n, 100);

    int choice, stackNo, value;

    while (true) {
        cout << "\nMENU\n";
        cout << "1. Push\n2. Pop\n3. Display One Stack\n4. Display All Stacks\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter stack number (0 to " << n - 1 << "): ";
            cin >> stackNo;
            cout << "Enter value: ";
            cin >> value;
            ms.push(stackNo, value);
            break;

        case 2:
            cout << "Enter stack number (0 to " << n - 1 << "): ";
            cin >> stackNo;
            ms.pop(stackNo);
            break;

        case 3:
            cout << "Enter stack number (0 to " << n - 1 << "): ";
            cin >> stackNo;
            ms.display(stackNo);
            break;

        case 4:
            ms.displayAll();
            break;

        case 5:
            return 0;

        default:
            cout << "Invalid option!\n";
        }
    }

    return 0;
}
