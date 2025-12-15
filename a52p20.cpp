#include <iostream>
using namespace std;

struct stack {
    char arr[50];
    int top;

    void init() {
        top = -1;
    }

    void push(char c) {
        arr[++top] = c;
    }

    char pop() {
        return arr[top--];
    }

    char peek() {
        return arr[top];
    }

    bool isEmpty() {
        return top == -1;
    }

    void print() {
        if (isEmpty()) {
            cout << "EMPTY";   
            return;
        }
        for (int i = 0; i <= top; i++) {
            cout << arr[i];
        }
    }

    int precedence(char c) {
        if (c == '+' || c == '-') {
            return 1;
        } else if (c == '*' || c == '/') {
            return 2;
        } else if (c == '^') {
            return 3;
        }
        return 0;
    }
};

//print postfix 
void printPostfix(char postfix[], int len) {
    if (len == 0) {
        cout << "-";
        return;
    }
    for (int i = 0; i < len; i++) {
        cout << postfix[i];
    }
}

int main() {
    char infix[50], postfix[50];
    stack s;
    s.init();

    cout << "Enter Infix Expression: ";
    cin >> infix;

    cout << "\nStepwise Conversion\n";
    cout << "--------------------------------------\n";
    cout << "Symbol\tStack\tPostfix\n";
    cout << "--------------------------------------\n";

    int i = 0, j = 0;
    int step = 1;

    while (infix[i] != '\0') {
        char c = infix[i];

        // Process current symbol
        if ((c >= 'a' && c <= 'z') ||
            (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9')) {
            postfix[j++] = c;
        }
        else if (c == '(') {
            s.push(c);
        }
        else if (c == ')') {
            while (!s.isEmpty() && s.peek() != '(') {
                postfix[j++] = s.pop();
            }
            s.pop(); // pop '('
        }
        else { // operator
            while (!s.isEmpty() && s.precedence(c) <= s.precedence(s.peek())) {
                postfix[j++] = s.pop();
            }
            s.push(c);
        }

        // Print current step
        cout << step++ << ") " << c << "\t";
        s.print();
        cout << "\t";
        printPostfix(postfix, j);
        cout << "\n";

        i++;
    }

    // Pop remaining operators from stack
    while (!s.isEmpty()) {
        postfix[j++] = s.pop();
        // Print current step
        cout << step++ << ") " << " \t";
        s.print();
        cout << "\t";
        printPostfix(postfix, j);
        cout << "\n";
    }

    postfix[j] = '\0';

    cout << "Final Postfix Expression: " << postfix << endl;

    return 0;
}
