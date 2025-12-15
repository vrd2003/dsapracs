#include <iostream>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
};

// Create a new node
Node* createNode(int key) {
    Node* t = new Node;
    t->key = key;
    t->left = t->right = NULL;
    return t;
}

// Insert a key in BST
Node* insert(Node* root, int key) {
    if (root == NULL)
        return createNode(key);

    if (key < root->key)
        root->left = insert(root->left, key);
    else
        root->right = insert(root->right, key);

    return root;
}

// Find the smallest node (for delete)
Node* findMin(Node* root) {
    while (root && root->left != NULL)
        root = root->left;
    return root;
}

// Delete a key from BST
Node* deleteNode(Node* root, int key) {
    if (root == NULL){
        return root;
    }

    if (key < root->key){
        root->left = deleteNode(root->left, key);
    }   

    else if (key > root->key){
        root->right = deleteNode(root->right, key);
    }

    else {
        // Case 1: No child
        if (root->left == NULL && root->right == NULL) {
            delete root;
            return NULL;
        }

        // Case 2: One child
        else if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Case 3: Two children
        Node* temp = findMin(root->right);
        root->key = temp->key;
        root->right = deleteNode(root->right, temp->key);
    }
    return root;
}

// Search a key in BST
bool search(Node* root, int key) {
    if (root == NULL) return false;
    if (root->key == key) return true;
    if (key < root->key){
        return search(root->left, key);
    } else {
        return search(root->right, key);
    }
}

// Inorder traversal (sorted display)
void inorder(Node* root) {
    if (root == NULL) {
        return;
    }

    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

int main() {
    Node* root = NULL;
    int choice, key;

    do {
        cout << "\n*** BST OPERATIONS ***\n";
        cout << "1. Insert\n";
        cout << "2. Delete\n";
        cout << "3. Find\n";
        cout << "4. Show (Inorder)\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter key to insert: ";
                cin >> key;
                root = insert(root, key);
                break;

            case 2:
                cout << "Enter key to delete: ";
                cin >> key;
                root = deleteNode(root, key);
                break;

            case 3:
                cout << "Enter key to find: ";
                cin >> key;
                if (search(root, key))
                    cout << key << " found in BST\n";
                else
                    cout << key << " NOT found in BST\n";
                break;

            case 4:
                cout << "BST (Inorder): ";
                inorder(root);
                cout << endl;
                break;

            case 5:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice\n";
        }

    } while (choice != 5);

    return 0;
}
