#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

//Create Node
Node* createNode(int val) {
    Node* t = new Node;
    t->data = val;
    t->left = t->right = NULL;
    return t;
}

//Insert in BST 
Node* insertNode(Node* root, int val) {
    if (root == NULL)
        return createNode(val);

    if (val < root->data)
        root->left = insertNode(root->left, val);
    else if (val > root->data)
        root->right = insertNode(root->right, val);

    return root;
}

//Find Minimum
int findMin(Node* root) {
    if (root == NULL) {
        cout << "Tree is empty!\n";
        return -1;
    }

    Node* p = root;
    while (p->left != NULL)
        p = p->left;

    return p->data;
}

//Find Maximum 
int findMax(Node* root) {
    if (root == NULL) {
        cout << "Tree is empty!\n";
        return -1;
    }

    Node* p = root;
    while (p->right != NULL)
        p = p->right;

    return p->data;
}

//Inorder Display
void inorder(Node* root) {
    if (root == NULL) {
        return;
    }

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

//Main Program
int main() {
    Node* root = NULL;
    int choice, val;

    while (true) {
        cout << "\n*** Binary Search Tree Operations ***\n";
        cout << "1. Insert\n";
        cout << "2. Find Minimum\n";
        cout << "3. Find Maximum\n";
        cout << "4. Display Inorder\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter value to insert: ";
            cin >> val;
            root = insertNode(root, val);
            break;

        case 2:
            cout << "Minimum value = " << findMin(root) << endl;
            break;

        case 3:
            cout << "Maximum value = " << findMax(root) << endl;
            break;

        case 4:
            cout << "Inorder traversal: ";
            inorder(root);
            cout << endl;
            break;

        case 5:
            return 0;

        default:
            cout << "Invalid choice!\n";
        }
    }

    return 0;
}
