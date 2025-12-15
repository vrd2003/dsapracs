#include <iostream>
using namespace std;

struct Employee {
    int id;
    string name;
    float salary;
    Employee* left;
    Employee* right;
};

// Create new node
Employee* createNode(int id, string name, float salary) {
    Employee* t = new Employee;
    t->id = id;
    t->name = name;
    t->salary = salary;
    t->left = t->right = NULL;
    return t;
}

// Insert employee record by emp-id
Employee* insert(Employee* root, int id, string name, float salary) {
    if (root == NULL){
        return createNode(id, name, salary);
    }
    if (id < root->id){
        root->left = insert(root->left, id, name, salary);
    } else {                                                            
        root->right = insert(root->right, id, name, salary);
    }
    return root;
}

// Search employee by emp-id
Employee* search(Employee* root, int id) {
    if (root == NULL || root->id == id){
        return root;
    }

    if (id < root->id){
        return search(root->left, id);
    } else {
        return search(root->right, id);
    }
}

// Display sorted employees (inorder)
void inorder(Employee* root) {
    if (root == NULL) {
        return;
    }

    inorder(root->left);
    cout << "ID: " << root->id 
         << ", Name: " << root->name 
         << ", Salary: " << root->salary << endl;
    inorder(root->right);
}

int main() {
    Employee* root = NULL;

    int choice;
    int id;
    string name;
    float salary;

    do {
        cout << "\n*** EMPLOYEE RECORD SYSTEM USING BST ***\n";
        cout << "1. Insert Employee\n";
        cout << "2. Search Employee\n";
        cout << "3. Show Employees (Sorted by ID)\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "Enter Employee ID: ";
                cin >> id;
                cout << "Enter Name: ";
                cin >> name;
                cout << "Enter Salary: ";
                cin >> salary;
                root = insert(root, id, name, salary);
                break;

            case 2:
                cout << "Enter Employee ID to search: ";
                cin >> id;
                {
                    Employee* e = search(root, id);
                    if (e != NULL) {
                        cout << "Record Found!\n";
                        cout << "ID: " << e->id 
                             << ", Name: " << e->name 
                             << ", Salary: " << e->salary << endl;
                    } else {
                        cout << "Employee NOT found.\n";
                    }
                }
                break;

            case 3:
                cout << "\n--- SORTED EMPLOYEE RECORDS ---\n";
                inorder(root);
                break;

            case 4:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 4);

    return 0;
}
