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

//Non-recursive Inorder 
void inorder(Node* root) {
    Node* stack[100];
    int top = -1;
    Node* curr = root;

    while (curr != NULL || top != -1) {
        while (curr != NULL) {
            stack[++top] = curr;
            curr = curr->left;
        }

        curr = stack[top--];
        cout << curr->data << " ";
        curr = curr->right;
    }
}

//Non-recursive Preorder
void preorder(Node* root) {
    if (root == NULL) {
        return;
    }

    Node* stack[100];
    int top = -1;

    stack[++top] = root;

    while (top != -1) {
        Node* curr = stack[top--];
        cout << curr->data << " ";

        if (curr->right) {
            stack[++top] = curr->right;
        }
        if (curr->left) {
            stack[++top] = curr->left;
        }
    }
}

//Count Leaf Nodes
int countLeafNodes(Node* root) {
    if (root == NULL) return 0;

    int leafCount = 0;

    Node* stack[100];
    int top = -1;
    stack[++top] = root;

    while (top != -1) {
        Node* curr = stack[top--];

        if (curr->left == NULL && curr->right == NULL) {
            leafCount++;
        }

        if (curr->right) {
            stack[++top] = curr->right;
        }
        if (curr->left) {
            stack[++top] = curr->left;
        }
    }

    return leafCount;
}

//Mirror Image 
void mirror(Node* root) {
    if (root == NULL) {
        return;
    }

    Node* stack[100];
    int top = -1;
    stack[++top] = root;

    while (top != -1) {
        Node* curr = stack[top--];

        // swap children
        Node* temp = curr->left;
        curr->left = curr->right;
        curr->right = temp;

        if (curr->left) {
            stack[++top] = curr->left;
        }
        if (curr->right) {
            stack[++top] = curr->right;
        }
    }
}

//Main Program
int main() {
    Node* root = NULL;
    int choice, val;

    while (true) {
        cout << "\n*** Binary Tree Operations ***\n";
        cout << "1. Insert node\n";
        cout << "2. Non-recursive Inorder\n";
        cout << "3. Non-recursive Preorder\n";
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
