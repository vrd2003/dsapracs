#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

// create new node
Node* createNode(int val) {
    Node* t = new Node;
    t->data = val;
    t->left = t->right = NULL;
    return t;
}

// Insert Node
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

// Minimum Value Node
Node* findMin(Node* root) {
    while (root && root->left != NULL){
        root = root->left;
    }
    return root;
}

// Delete Node
Node* deleteNode(Node* root, int key) {
    if (root == NULL){
        return root;
    }

    if (key < root->data){
        root->left = deleteNode(root->left, key);
    }
    else if (key > root->data){
        root->right = deleteNode(root->right, key);
    }
    else {
        // Case 1: No child
        if (root->left == NULL && root->right == NULL) {
            delete root;
            return NULL;
        }

        // Case 2: One child
        if (root->left == NULL) {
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
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

// Queue for Level Order Traversal
struct Queue {
    Node* arr[100];
    int front, rear;

    void init() {
        front = rear = -1;
    }

    bool isEmpty() {
        return front == -1 || front > rear;
    }

    void enqueue(Node* x) {
        if (rear == 99) {
            cout << "Queue Overflow\n";
            return;
        }
        if (front == -1){
            front = 0;
        }
        arr[++rear] = x;
    }

    Node* dequeue() {
        if (isEmpty()) {
            cout << "Queue Underflow\n";
            return NULL;
        }
        return arr[front++];
    }
};

// Display
void levelOrder(Node* root) {
    if (root == NULL) {
        cout << "Tree is empty.\n";
        return;
    }

    Queue q;
    q.init();

    q.enqueue(root);

    while (!q.isEmpty()) {
        Node* temp = q.dequeue();
        cout << temp->data << " ";

        if (temp->left)
            q.enqueue(temp->left);

        if (temp->right)
            q.enqueue(temp->right);
    }
    cout << endl;
}

//Main Function
int main() {
    Node* root = NULL;
    int choice, val;

    while (true) {
        cout << "\n*** Binary Search Tree Operations ***\n";
        cout << "1. Insert\n";
        cout << "2. Delete\n";
        cout << "3. Level-wise Display\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value to insert: ";
            cin >> val;
            root = insertNode(root, val);
            break;

        case 2:
            cout << "Enter value to delete: ";
            cin >> val;
            root = deleteNode(root, val);
            break;

        case 3:
            cout << "Display: ";
            levelOrder(root);
            break;

        case 4:
            return 0;

        default:
            cout << "Invalid choice!\n";
        }
    }
    return 0;
}
