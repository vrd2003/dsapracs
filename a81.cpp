#include <iostream>
using namespace std;

struct Node {
    string name;
    int marks;
    Node* left;
    Node* right;
};

Node* createNode(string name, int marks) {
    Node* t = new Node;
    t->name = name;
    t->marks = marks;
    t->left = t->right = NULL;
    return t;
}

// Insert by marks
Node* insert(Node* root, string name, int marks) {
    if (!root){ 
        return createNode(name, marks);
    }
    if (marks < root->marks){
        root->left = insert(root->left, name, marks);
    } else {
        root->right = insert(root->right, name, marks);
    }

    return root;
}

// Assign roll numbers
void assignRollNumbers(Node* root, int &rollNo) {
    if (!root) {
        return;
    }

    // Reverse inorder
    assignRollNumbers(root->right, rollNo);

    cout << "Roll No. " << rollNo << " = " << root->name << " (Marks: " << root->marks << ")\n";
    rollNo++;

    assignRollNumbers(root->left, rollNo);
}

int main() {
    Node* root = NULL;
    int n;
    string name;
    int marks;

    cout << "Enter number of students: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "\nEnter name of student " << i+1 << ": ";
        cin >> name;

        cout << "Enter marks: ";
        cin >> marks;

        root = insert(root, name, marks);
    }

    cout << "\n*** Assigned Roll Numbers ***\n";
    int rollNo = 1;
    assignRollNumbers(root, rollNo);

    return 0;
}
