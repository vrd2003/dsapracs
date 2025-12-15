// Write a C++ program to store a binary number using a doubly 
// linked list. Implement the following functions: 
// a) Calculate and display the 1’s complement and 2’s complement 
// of the stored binary number. 
//  b) Perform addition of two binary numbers represented using 
// doubly linked lists and display the result. 

#include <iostream>
using namespace std;

struct Node {
    int bit;            // 0 or 1
    Node* prev;
    Node* next;
};

class BinaryDLL {
private:
    Node* head;
    Node* tail;

public:
    BinaryDLL() {
        head = NULL;
        tail = NULL;
    }

    // Insert bit at end
    void insertBit(int b) {
        Node* temp = new Node;
        temp->bit = b;
        temp->prev = NULL;
        temp->next = NULL;

        if (head == NULL) {
            head = temp;
            tail = temp;
        } else {
            tail->next = temp;
            temp->prev = tail;
            tail = temp;
        }
    }

    // Display the binary number
    void display() {
        Node* p = head;
        while (p != NULL) {
            cout << p->bit;
            p = p->next;
        }
    }

    // 1's Complement
    BinaryDLL onesComplement() {
        BinaryDLL result;
        Node* p = head;

        while (p != NULL) {
            int newBit;
            if (p->bit == 0) {
                newBit = 1;
            } else {
                newBit = 0;
            }
            result.insertBit(newBit);
            p = p->next;
        }
        return result;
    }

    // 2's Complement = 1's complement + 1
    BinaryDLL twosComplement() {
        BinaryDLL oneComp = onesComplement();

        Node* p = oneComp.tail;
        int carry = 1;

        while (p != NULL && carry == 1) {
            int sum = p->bit + carry;
            p->bit = sum % 2;
            carry = sum / 2;
            p = p->prev;
        }

        // if carry still exists (overflow), add a new bit at front
        if (carry == 1) {
            Node* newNode = new Node;
            newNode->bit = 1;
            newNode->prev = NULL;
            newNode->next = oneComp.head;
            oneComp.head->prev = newNode;
            oneComp.head = newNode;
        }

        return oneComp;
    }

    // Insert at front (used in addition result)
    void insertFront(int b) {
        Node* temp = new Node;
        temp->bit = b;
        temp->prev = NULL;
        temp->next = NULL;

        if (head == NULL) {
            head = temp;
            tail = temp;
        } else {
            temp->next = head;
            head->prev = temp;
            head = temp;
        }
    }

    // ADD two binary DLL numbers
    static BinaryDLL add(BinaryDLL A, BinaryDLL B) {
        BinaryDLL result;

        Node* p = A.tail;
        Node* q = B.tail;

        int carry = 0;

        // add from LSB to MSB
        while (p != NULL || q != NULL || carry != 0) {

            int x;
            if (p != NULL) {
                x = p->bit;
            } else {
                x = 0;
            }

            int y;
            if (q != NULL) {
                y = q->bit;
            } else {
                y = 0;
            }

            int sum = x + y + carry;
            int newBit = sum % 2;
            carry = sum / 2;

            result.insertFront(newBit);

            if (p != NULL) {
                p = p->prev;
            }
            if (q != NULL) {
                q = q->prev;
            }
        }

        return result;
    }
};

int main() {
    BinaryDLL num1, num2;

    string input;

    cout << "Enter binary number 1: ";
    cin >> input;

    int i = 0;
    while (i < input.length()) {
        char c = input[i];
        int bit = c - '0';
        num1.insertBit(bit);
        i++;
    }

    cout << "Enter binary number 2: ";
    cin >> input;

    i = 0;
    while (i < input.length()) {
        char c = input[i];
        int bit = c - '0';
        num2.insertBit(bit);
        i++;
    }

    cout << "\nBinary Number 1: ";
    num1.display();

    cout << "\n1's Complement: ";
    BinaryDLL one1 = num1.onesComplement();
    one1.display();

    cout << "\n2's Complement: ";
    BinaryDLL two1 = num1.twosComplement();
    two1.display();

    cout << "\n\nBinary Number 2: ";
    num2.display();

    cout << "\n1's Complement: ";
    BinaryDLL one2 = num2.onesComplement();
    one2.display();

    cout << "\n2's Complement: ";
    BinaryDLL two2 = num2.twosComplement();
    two2.display();

    cout << "\n\nAddition Result: ";
    BinaryDLL sum = BinaryDLL::add(num1, num2);
    sum.display();

    cout << "\n";
    return 0;
}
