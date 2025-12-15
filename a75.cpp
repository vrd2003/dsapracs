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
    Node* t = createNode(val);

    if (root == NULL){
        return t;
    }
    //queue
    Node* q[100];
    int front = 0, rear = 0;

    q[rear++] = root;

    while (front < rear) {
        Node* temp = q[front++];

        if (temp->left == NULL) {
            temp->left = t;
            break;
        } else {
            q[rear++] = temp->left;
        }

        if (temp->right == NULL) {
            temp->right = t;
            break;
        } else {
            q[rear++] = temp->right;
        }
    }
    return root;
}

//Recursive Inorder 
void inorder(Node* root) {
    if (root == NULL) {
        return;
    }

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

//Recursive Preorder 
void preorder(Node* root) {
    if (root == NULL) {
        return;
    }

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

//Count Leaf Nodes 
int countLeafNodes(Node* root) {
    if (root == NULL) {
        return 0;
    }

    if (root->left == NULL && root->right == NULL) {
        return 1;
    }

    return countLeafNodes(root->left) + countLeafNodes(root->right);
}

//Mirror Image
void mirror(Node* root) {
    if (root == NULL){
        return;
    }
    // Swap left & right child
    Node* temp = root->left;
    root->left = root->right;
    root->right = temp;

    mirror(root->left);
    mirror(root->right);
}

//
int main() {
    Node* root = NULL;
    int choice, val;

    while (true) {
        cout << "\n***Binary Tree Operations***\n";
        cout << "1. Insert Node\n";
        cout << "2. Inorder Traversal (Recursive)\n";
        cout << "3. Preorder Traversal (Recursive)\n";
        cout << "4. Count Leaf Nodes\n";
        cout << "5. Mirror Image\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value: ";
            cin >> val;
            root = insertNode(root, val);
            break;

        case 2:
            cout << "Inorder Traversal: ";
            inorder(root);
            cout << endl;
            break;

        case 3:
            cout << "Preorder Traversal: ";
            preorder(root);
            cout << endl;
            break;

        case 4:
            cout << "Number of Leaf Nodes = " << countLeafNodes(root) << endl;
            break;

        case 5:
            mirror(root);
            cout << "Mirror image created.\n";
            break;

        case 6:
            return 0;

        default:
            cout << "Invalid choice!\n";
        }
    }
}
