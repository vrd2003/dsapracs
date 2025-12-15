#include <iostream>
using namespace std;

struct Stack {
    char arr[100];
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
};

// Function to check if two brackets match
bool isMatchingPair(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

int main() {
    char expr[100];
    cout << "Enter parentheses string: ";
    cin >> expr;

    Stack s;
    s.init();

    for (int i = 0; expr[i] != '\0'; i++) {
        char c = expr[i];

        // If opening bracket then push into stack
        if (c == '(' || c == '{' || c == '[') {
            s.push(c);
        }
        // If closing bracket then check for match
        else if (c == ')' || c == '}' || c == ']') {
            // If stack empty then it is unbalanced
            if (s.isEmpty()) {
                cout << "Not Balanced\n";
                return 0;
            }
            // If top doesn't match then it is unbalanced
            if (!isMatchingPair(s.pop(), c)) {
                cout << "Not Balanced\n";
                return 0;
            }
        }
    }

    if (s.isEmpty()){
        cout << "Balanced\n";
    }
    else{
        cout << "Not Balanced\n";
    }
    return 0;
}
