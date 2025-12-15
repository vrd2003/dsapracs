#include <iostream>
using namespace std;

struct Stack {
    int arr[50];
    int top;

    void init() {
        top = -1;
    }

    void push(int x) {
        arr[++top] = x;
    }

    int pop() {
        return arr[top--];
    }

    bool isEmpty() {
        return top == -1;
    }
};

int main() {
    char postfix[50];
    Stack s;
    s.init();

    cout << "Enter postfix expression: ";
    cin >> postfix;

    for (int i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];

        // If operand (single digit)
        if (c >= '0' && c <= '9') {
            s.push(c - '0');   
        }
        // If operator
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            int b = s.pop();
            int a = s.pop();
            int result;

            switch(c) {
                case '+': 
                  result = a + b;
                  break;
                case '-': 
                  result = a - b;
                  break;
                case '*': 
                  result = a * b;
                  break;
                case '/': 
                  result = a / b;
                  break;
            }

            s.push(result);
        }
    }

    cout << "Result = " << s.pop() << endl;

    return 0;
}
