#include <iostream>
using namespace std;

struct Product {
    string code;
    string name;
    float price;
    int quantity;
    string dateReceived;
    string expirationDate;

    Product* left;
    Product* right;
};

// Create new product node
Product* createNode(string code, string name, float price, int quantity,
                    string dateReceived, string expirationDate) {
    Product* p = new Product;
    p->code = code;
    p->name = name;
    p->price = price;
    p->quantity = quantity;
    p->dateReceived = dateReceived;
    p->expirationDate = expirationDate;

    p->left = p->right = NULL;
    return p;
}

// Insert product by NAME (BST key)
Product* insert(Product* root, string code, string name, float price, int quantity,
                string dateReceived, string expirationDate) {
    if (root == NULL){
        return createNode(code, name, price, quantity, dateReceived, expirationDate);
    }

    if (name < root->name){
        root->left = insert(root->left, code, name, price, quantity, dateReceived, expirationDate);
    } else {
        root->right = insert(root->right, code, name, price, quantity, dateReceived, expirationDate);
    }

    return root;
}

// Compare dates in YYYY-MM-DD format
bool isExpired(string today, string expiry) {
    return expiry < today;
}

// Find minimum (for deletion)
Product* findMin(Product* root) {
    while (root && root->left){
        root = root->left;
    }
    return root;
}

// Delete product using PRODUCT CODE
Product* deleteByCode(Product* root, string code, bool &deleted) {
    if (!root) {
        return NULL;
    }

    // Go left or right based on NAME (BST key)
    if (code < root->code){
        root->left = deleteByCode(root->left, code, deleted);
    } else if (code > root->code){
        root->right = deleteByCode(root->right, code, deleted);
    }

    // Code matches
    if (root->code == code) {
        deleted = true;

        // Case 1: No child
        if (!root->left && !root->right) {
            delete root;
            return NULL;
        }

        // Case 2: One child
        if (!root->left) {
            Product* temp = root->right;
            delete root;
            return temp;
        }
        if (!root->right) {
            Product* temp = root->left;
            delete root;
            return temp;
        }

        // Case 3: Two children
        Product* temp = findMin(root->right);
        root->code = temp->code;
        root->name = temp->name;
        root->price = temp->price;
        root->quantity = temp->quantity;
        root->dateReceived = temp->dateReceived;
        root->expirationDate = temp->expirationDate;

        root->right = deleteByCode(root->right, temp->code, deleted);
    }

    return root;
}


// Delete all expired products
Product* deleteExpired(Product* root, string today) {
    if (!root) return NULL;

    // First recursively clean left and right subtrees
    root->left = deleteExpired(root->left, today);
    root->right = deleteExpired(root->right, today);

    // If current node is expired, delete it
    if (isExpired(today, root->expirationDate)) {

        // Node with no child
        if (!root->left && !root->right) {
            delete root;
            return NULL;
        }

        // Node with 1 child
        if (!root->left) {
            Product* temp = root->right;
            delete root;
            return temp;
        }
        if (!root->right) {
            Product* temp = root->left;
            delete root;
            return temp;
        }

        // Node with 2 children
        Product* temp = findMin(root->right);

        root->code = temp->code;
        root->name = temp->name;
        root->price = temp->price;
        root->quantity = temp->quantity;
        root->dateReceived = temp->dateReceived;
        root->expirationDate = temp->expirationDate;

        root->right = deleteExpired(root->right, today);
    }

    return root;
}

// Display (inorder) = sorted by product name
void inorder(Product* root) {
    if (!root) return;
    inorder(root->left);

    cout << "\nName: " << root->name
         << "\nCode: " << root->code
         << "\nPrice: " << root->price
         << "\nQuantity: " << root->quantity
         << "\nReceived: " << root->dateReceived
         << "\nExpires: " << root->expirationDate
         << "\n---------------------";

    inorder(root->right);
}

int main() {
    Product* root = NULL;
    int choice;
    string today;

    cout << "Enter today's date (YYYY-MM-DD): ";
    cin >> today;

    do {
        cout << "\n\n*** PRODUCT INVENTORY DELETION SYSTEM ***\n";
        cout << "1. Insert Product\n";
        cout << "2. Delete Product by Product Code\n";
        cout << "3. Delete All Expired Products\n";
        cout << "4. Show Inventory (Inorder)\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string code, name, dateR, dateE;
            float price;
            int qty;

            cout << "Enter Product Code: ";
            cin >> code;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Price: ";
            cin >> price;
            cout << "Enter Quantity: ";
            cin >> qty;
            cout << "Enter Date Received (YYYY-MM-DD): ";
            cin >> dateR;
            cout << "Enter Expiration Date (YYYY-MM-DD): ";
            cin >> dateE;

            root = insert(root, code, name, price, qty, dateR, dateE);
        }

        else if (choice == 2) {
            string code;
            bool deleted = false;
            cout << "Enter Product Code to delete: ";
            cin >> code;

            root = deleteByCode(root, code, deleted);
            if (deleted){
                cout << "Product deleted successfully.\n";
            } else {       
                cout << "Product NOT found.\n";
            }
        }

        else if (choice == 3) {
            root = deleteExpired(root, today);
            cout << "All expired products deleted.\n";
        }

        else if (choice == 4) {
            cout << "\n*** INVENTORY (SORTED) ***\n";
            inorder(root);
        }

        else if (choice == 5) {
            cout << "Exiting...\n";
        }

        else {
            cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}
