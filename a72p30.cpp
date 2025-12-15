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

//Insert Node
Node* insertNode(Node* root, int val) {
    if (root == NULL){
        return createNode(val);
    }

    if (val < root->data){
        root->left = insertNode(root->left, val);
    }
    else if (val > root->data){
        root->right = insertNode(root->right, val);
    }

    return root;
}

//Count Nodes
int countNodes(Node* root) {
    if (root == NULL){
        return 0;
    }
    return 1 + countNodes(root->left) + countNodes(root->right);
}

//Height of BST 
int height(Node* root) {
    if (root == NULL){  
        return 0;
    }
    int lh = height(root->left);
    int rh = height(root->right);

    return (lh > rh ? lh : rh) + 1;
}

//Mirror Image
Node* mirror(Node* root) {
    if (root == NULL){
        return NULL;
    }

    // Swap left and right
    Node* temp = root->left;
    root->left = root->right;
    root->right = temp;

    // Recursively mirror subtrees
    mirror(root->left);
    mirror(root->right);

    return root;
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

//Main Function
int main() {
    Node* root = NULL;
    int choice, val;

    while (true) {
        cout << "\n--- Binary Search Tree Operations ---\n";
        cout << "1. Insert\n";
        cout << "2. Count number of nodes\n";
        cout << "3. Compute height of BST\n";
        cout << "4. Mirror image\n";
        cout << "5. Display inorder\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter value to insert: ";
            cin >> val;
            root = insertNode(root, val);
            break;

        case 2:
            cout << "Total number of nodes = " << countNodes(root) << endl;
            break;

        case 3:
            cout << "Height of BST = " << height(root) << endl;
            break;

        case 4:
            mirror(root);
            cout << "Mirror image created.\n";
            break;

        case 5:
            cout << "Inorder traversal: ";
            inorder(root);
            cout << endl;
            break;

        case 6:
            return 0;

        default:
            cout << "Invalid choice!\n";
        }
    }

    return 0;
}
