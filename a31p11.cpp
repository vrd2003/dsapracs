// Implementation of Singly Linked List to Manage ‘Vertex Club’ 
// Membership Records. 
// The Department of Computer Engineering has a student club 
// named ‘Vertex Club’ for second, third, and final year students. 
// The first member is the President and the last member is the 
// Secretary. Write a C++ program to: 
// ● Add/delete members (including President/Secretary) 
// ● Count members 
// ● Display members 
// ● Concatenate two division lists 
//  Also implement: reverse, search by PRN, and sort by 
// PRN operations.

#include <iostream>
using namespace std;

struct Node {
    int prn;
    string name;
    Node* next;
};

class VertexClub {
private:
    Node* head;

public:
    VertexClub() { head = NULL; }

    // Add President
    void addPresident(int prn, string name) {
        Node* temp = new Node{prn, name, head};
        head = temp;
        cout << "President Added.\n";
    }

    // Add Secretary
    void addSecretary(int prn, string name) {
        Node* temp = new Node{prn, name, NULL};

        if (head == NULL) {
            head = temp;
            return;
        }

        Node* p = head;
        while (p->next != NULL){
            p = p->next;
        }
        p->next = temp;

        cout << "Secretary Added.\n";
    }

    // Add Member Between President & Secretary
    void addMember(int prn, string name) {
        if (head == NULL) {
            cout << "No members! Adding as President.\n";
            addPresident(prn, name);
            return;
        }

        Node* temp = new Node{prn, name, head->next};
        head->next = temp;
        cout << "Member Added.\n";
    }

    // Delete President
    void deletePresident() {
        if (head == NULL) {
            cout << "List empty!\n";
            return;
        }

        Node* temp = head;
        head = head->next;
        delete temp;

        cout << "President Deleted.\n";
    }

    // Delete Secretary
    void deleteSecretary() {
        if (head == NULL) {
            cout << "List empty!\n";
            return;
        }

        if (head->next == NULL) {
            delete head;
            head = NULL;
            cout << "Secretary Deleted.\n";
            return;
        }

        Node* p = head;
        while (p->next->next != NULL) p = p->next;

        delete p->next;
        p->next = NULL;
        cout << "Secretary Deleted.\n";
    }

    // Delete Member by PRN
    void deleteMember(int prn) {
        if (head == NULL) {
            cout << "List empty!\n";
            return;
        }

        if (head->prn == prn) { deletePresident(); return; }

        Node* p = head;
        while (p->next != NULL && p->next->prn != prn)
            p = p->next;

        if (p->next == NULL) {
            cout << "Member not found!\n";
            return;
        }

        Node* temp = p->next;
        p->next = temp->next;
        delete temp;

        cout << "Member Deleted.\n";
    }

    // Count Members
    int countMembers() {
        int count = 0;
        Node* p = head;
        while (p != NULL) {
            count++;
            p = p->next;
        }
        return count;
    }

    // Display Members
    void display() {
        if (head == NULL) {
            cout << "No members in club.\n";
            return;
        }

        Node* p = head;
        cout << "\nVertex Club Members:\n";

        while (p != NULL) {
            cout << p->prn << " - " << p->name;

            if (p == head) cout << " (President)";
            else if (p->next == NULL) cout << " (Secretary)";

            cout << endl;
            p = p->next;
        }
    }

    // Search by PRN
    void search(int prn) {
        Node* p = head;
        while (p != NULL) {
            if (p->prn == prn) {
                cout << "Member Found: " << p->name << endl;
                return;
            }
            p = p->next;
        }
        cout << "PRN not found.\n";
    }


    // Reverse Linked List
    void reverse() {
        Node *prev = NULL, *curr = head, *next = NULL;

        while (curr != NULL) {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        head = prev;

        cout << "List Reversed.\n";
    }

    // Sort Members by PRN (Bubble Sort)
    void sortList() {
        if (head == NULL || head->next == NULL)
            return;

        for (Node* i = head; i->next != NULL; i = i->next) {
            for (Node* j = head; j->next != NULL; j = j->next) {
                if (j->prn > j->next->prn) {
                    swap(j->prn, j->next->prn);
                    swap(j->name, j->next->name);
                }
            }
        }
        cout << "List Sorted by PRN.\n";
    }

    // Concatenate Two Division Lists
    void concatenate(VertexClub &other) {
        if (head == NULL) {
            head = other.head;
            return;
        }

        Node* p = head;
        while (p->next != NULL)
            p = p->next;

        p->next = other.head;

        cout << "Lists concatenated.\n";
    }
};


//Main Function
int main() {
    VertexClub divA, divB;
    int choice, prn;
    string name;

    while (true) {
        cout << "\n*** Vertex Club Menu ***\n";
        cout << "1. Add President\n2. Add Secretary\n3. Add Member\n";
        cout << "4. Delete President\n5. Delete Secretary\n6. Delete Member\n";
        cout << "7. Count Members\n8. Display Members\n9. Search by PRN\n";
        cout << "10. Reverse List\n11. Sort List\n12. Concatenate Division A + B\n";
        cout << "13. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter PRN & Name: ";
                cin >> prn >> name;
                divA.addPresident(prn, name);
                break;

            case 2:
                cout << "Enter PRN & Name: ";
                cin >> prn >> name;
                divA.addSecretary(prn, name);
                break;

            case 3:
                cout << "Enter PRN & Name: ";
                cin >> prn >> name;
                divA.addMember(prn, name);
                break;

            case 4:
                divA.deletePresident();
                break;

            case 5:
                divA.deleteSecretary();
                break;

            case 6:
                cout << "Enter PRN to delete: ";
                cin >> prn;
                divA.deleteMember(prn);
                break;

            case 7:
                cout << "Total Members: " << divA.countMembers() << endl;
                break;

            case 8:
                divA.display();
                break;

            case 9:
                cout << "Enter PRN to search: ";
                cin >> prn;
                divA.search(prn);
                break;

            case 10:
                divA.reverse();
                break;

            case 11:
                divA.sortList();
                break;

            case 12:
                divA.concatenate(divB);
                break;

            case 13:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
