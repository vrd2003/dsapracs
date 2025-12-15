// In the Second Year Computer Engineering class, there are two 
// groups of students based on their favorite sports: 
 
// ● Set A includes students who like Cricket. 
// ● Set B includes students who like Football. 
// Write a C++ program to represent these two sets using linked 
// lists and perform the following operations: 
// a) Find and display the set of students who like both Cricket and 
// Football. 
//  b) Find and display the set of students who like either Cricket or 
// Football, but not both. 
//  c) Display the number of students who like neither Cricket nor 
// Football. 

#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    Node* next;
};

// Insert at end
Node* insertEnd(Node* head, string name) {
    Node* temp = new Node{name, NULL};
    if (!head) return temp;

    Node* p = head;
    while (p->next) p = p->next;
    p->next = temp;
    return head;
}

// Search if name exists
bool search(Node* head, string name) {
    Node* p = head;
    while (p) {
        if (p->name == name) return true;
        p = p->next;
    }
    return false;
}

// Display list
void display(Node* head) {
    if (!head) {
        cout << "{ }";
        return;
    }
    cout << "{ ";
    Node* p = head;
    while (p) {
        cout << p->name;
        if (p->next) cout << ", ";
        p = p->next;
    }
    cout << " }";
}

// INTERSECTION 
Node* intersection(Node* A, Node* B) {
    Node* result = NULL;
    Node* p = A;

    while (p) {
        if (search(B, p->name))
            result = insertEnd(result, p->name);
        p = p->next;
    }
    return result;
}

// SYMMETRIC DIFFERENCE 
Node* symmetricDifference(Node* A, Node* B) {
    Node* result = NULL;

    // Elements in A but not in B
    Node* p = A;
    while (p) {
        if (!search(B, p->name))
            result = insertEnd(result, p->name);
        p = p->next;
    }

    // Elements in B but not in A
    p = B;
    while (p) {
        if (!search(A, p->name))
            result = insertEnd(result, p->name);
        p = p->next;
    }

    return result;
}

// Count nodes
int countNodes(Node* head) {
    int c = 0;
    Node* p = head;
    while (p) {
        c++;
        p = p->next;
    }
    return c;
}

int main() {

    Node* A = NULL;   // Cricket lovers
    Node* B = NULL;   // Football lovers

    int n, total;
    string name;

    cout << "Enter total number of students in class: ";
    cin >> total;

    cout << "Enter number of students who like Cricket: ";
    cin >> n;
    cout << "Enter their names:\n";
    for (int i = 0; i < n; i++) {
        cin >> name;
        A = insertEnd(A, name);
    }

    cout << "Enter number of students who like Football: ";
    cin >> n;
    cout << "Enter their names:\n";
    for (int i = 0; i < n; i++) {
        cin >> name;
        B = insertEnd(B, name);
    }

    cout << "\nSet A (Cricket lovers): ";
    display(A);
    cout << "\nSet B (Football lovers): ";
    display(B);
    cout << "\n";

    Node* both = intersection(A, B);
    cout << "\n(a) Students who like BOTH Cricket and Football: ";
    display(both);

    Node* eitherNotBoth = symmetricDifference(A, B);
    cout << "\n(b) Students who like EITHER Cricket or Football but NOT both: ";
    display(eitherNotBoth);

    int onlyA = countNodes(A);
    int onlyB = countNodes(B);


    int intersectionCount = countNodes(both);
    int unionCount = onlyA + onlyB - intersectionCount;

    int neither = total - unionCount;

    cout << "\n(c) Number of students who like NEITHER Cricket nor Football: "
         << neither << "\n";

    return 0;
}
