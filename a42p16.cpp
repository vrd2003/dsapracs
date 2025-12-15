#include <iostream>
using namespace std;

struct Node {
    int coeff, pow;
    Node* next;
};

Node* insert(Node* head, int c, int p) {
    Node* t = new Node;
    t->coeff = c; 
    t->pow = p; 
    t->next = NULL;

    if (!head) return t;
    Node* x = head;
    while (x->next) {
        x = x->next;
    }
    x->next = t;
    return head;
}

void print(Node* h) {
    while (h) {
        cout << h->coeff << "x^" << h->pow;
        if (h->next) {
            cout << " + ";
        }
        h = h->next;
    }
}

Node* add(Node* p1, Node* p2) {
    Node* r = NULL;

    while (p1 && p2) {
        if (p1->pow == p2->pow) {
            r = insert(r, p1->coeff + p2->coeff, p1->pow);
            p1 = p1->next;
            p2 = p2->next;
        } else if (p1->pow > p2->pow) {
            r = insert(r, p1->coeff, p1->pow);
            p1 = p1->next;
        } else {
            r = insert(r, p2->coeff, p2->pow);
            p2 = p2->next;
        }
    }
    while (p1) { 
        r = insert(r, p1->coeff, p1->pow); 
        p1=p1->next;
     }
    while (p2) { 
        r = insert(r, p2->coeff, p2->pow); 
        p2=p2->next; 
    }

    return r;
}

int main() {
    Node *p1=NULL, *p2=NULL;
    int n, c, p;

    cout << "Enter terms in P1: ";
    cin >> n;
    for (int i=0;i<n;i++){
        cin >> c >> p;
        p1 = insert(p1,c,p);
    }

    cout << "Enter terms in P2: ";
    cin >> n;
    for (int i=0;i<n;i++){
        cin >> c >> p;
        p2 = insert(p2,c,p);
    }

    cout << "P1 = "; 
    print(p1);
    cout << "\nP2 = "; 
    print(p2);

    Node* r = add(p1,p2);
    cout << "\nSum = "; 
    print(r);

    return 0;
}
