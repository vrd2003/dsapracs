#include <iostream>
#include <string>
using namespace std;

#define ATOM 0
#define SUBLIST 1

struct GNode {
    int tag;        
    string data;
    GNode* down;
    GNode* next;
};

GNode* createAtom(string value) {
    GNode* node = new GNode;
    node->tag = ATOM;
    node->data = value;
    node->down = NULL;
    node->next = NULL;
    return node;
}

GNode* createSublist() {
    GNode* node = new GNode;
    node->tag = SUBLIST;
    node->data = "";
    node->down = NULL;
    node->next = NULL;
    return node;
}

// Skip white spaces
void skipSpaces(string& s, int& i) {
    while (i < s.length() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n')){
        i++;
    }
}

GNode* parseSet(string& s, int& i) {
    skipSpaces(s, i);
    if (s[i] != '{') {
        return NULL;
    }
    i++;  // skip '{'

    GNode* head = NULL;
    GNode* tail = NULL;

    while (i < s.length()) {
        skipSpaces(s, i);

        if (s[i] == '}') {
            i++;  // skip '}'
            return head;
        }

        GNode* node = NULL;

        if (s[i] == '{') {
            // SUBLIST
            node = createSublist();
            node->down = parseSet(s, i);
        }
        else {
            // ATOM
            string atom = "";
            while (i < s.length() && s[i] != ',' && s[i] != '}' ) {
                if (s[i] != ' ') {
                    atom += s[i];
                }
                i++;
            }
            node = createAtom(atom);
        }

        // Insert into list
        if (!head){
            head = tail = node;
        }
        else {
            tail->next = node;
            tail = node;
        }

        skipSpaces(s, i);
        if (s[i] == ',') i++;
    }

    return head;
}

void display(GNode* head) {
    cout << "{";
    GNode* p = head;

    while (p != NULL) {
        if (p->tag == ATOM) {
            cout << p->data;
        } 
        else {
            display(p->down);
        }

        if (p->next != NULL)
            cout << ", ";

        p = p->next;
    }
    cout << "}";
}

int main() {
    string input;

    cout << "Enter a Set (with any format):\n";
    getline(cin, input);

    int index = 0;
    GNode* set = parseSet(input, index);

    cout << "\nCorrect Set Format:\n";
    display(set);

    cout << endl;
    return 0;
}
