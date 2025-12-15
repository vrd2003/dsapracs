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

// Insert into BST by product name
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

// Display all products using inorder traversal
void inorder(Product* root) {
    if (root == NULL) {
        return;
    }

    inorder(root->left);

    cout << "\nProduct Name: " << root->name
         << "\nCode: " << root->code
         << "\nPrice: " << root->price
         << "\nQuantity: " << root->quantity
         << "\nDate Received: " << root->dateReceived
         << "\nExpiration Date: " << root->expirationDate
         << "\n------------------------";

    inorder(root->right);
}

// Check if product is expired
bool isExpired(string today, string expiry) {
    return expiry < today; 
    // Lexicographic compare works if format = YYYY-MM-DD
}

// List expired items in prefix (preorder) order
void listExpired(Product* root, string today) {
    if (root == NULL) {
        return;
    }

    // Visit Node First
    if (isExpired(today, root->expirationDate)) {
        cout << "\n(EXPIRED) " << root->name 
             << " | Code: " << root->code 
             << " | Expired: " << root->expirationDate;
    }

    // Then Left and Right
    listExpired(root->left, today);
    listExpired(root->right, today);
}

int main() {
    Product* root = NULL;
    int choice;

    string code, name, dateReceived, expirationDate;
    float price;
    int quantity;

    string today;  

    cout << "Enter today's date (YYYY-MM-DD): ";
    cin >> today;

    do {
        cout << "\n\n*** PRODUCT INVENTORY SYSTEM USING BST ***\n";
        cout << "1. Insert Product\n";
        cout << "2. Display All Products (Inorder)\n";
        cout << "3. List Expired Products (Preorder)\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "\nEnter Product Code: ";
                cin >> code;
                cout << "Enter Product Name: ";
                cin >> name;
                cout << "Enter Price: ";
                cin >> price;
                cout << "Enter Quantity: ";
                cin >> quantity;
                cout << "Enter Date Received (YYYY-MM-DD): ";
                cin >> dateReceived;
                cout << "Enter Expiration Date (YYYY-MM-DD): ";
                cin >> expirationDate;

                root = insert(root, code, name, price, quantity, dateReceived, expirationDate);
                break;

            case 2:
                cout << "\n--- INVENTORY LIST (SORTED BY PRODUCT NAME) ---\n";
                inorder(root);
                break;

            case 3:
                cout << "\n*** EXPIRED PRODUCT LIST (PREORDER) ***\n";
                listExpired(root, today);
                break;

            case 4:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!";
        }

    } while (choice != 4);

    return 0;
}
