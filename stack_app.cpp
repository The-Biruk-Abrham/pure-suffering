#include <iostream>
#include <string>
#include <cmath>
using namespace std;

const int MAX_STACK = 100;


struct CharArrayStack {
    char items[MAX_STACK];
    int top;

    CharArrayStack() { top = -1; }
    bool isEmpty() { return top < 0; }
    bool isFull() { return top >= MAX_STACK - 1; }

    void push(char ch) {
        if (!isFull()) {
            items[++top] = ch;
        }
    }

    char pop() {
        if (!isEmpty()) {
            return items[top--];
        }
        return '\0';
    }
};


struct IntArrayStack {
    int items[MAX_STACK];
    int top;

    IntArrayStack() { top = -1; }
    bool isEmpty() { return top < 0; }
    bool isFull() { return top >= MAX_STACK - 1; }
    int size() { return top + 1; }

    void push(int val) {
        if (!isFull()) {
            items[++top] = val;
        }
    }

    int pop() {
        if (!isEmpty()) {
            return items[top--];
        }
        return 0;
    }
};


struct IntNode {
    int data;
    IntNode *next;
};

struct IntLinkedStack {
    IntNode *topPtr;

    IntLinkedStack() { topPtr = NULL; }
    bool isEmpty() { return topPtr == NULL; }

    void push(int val) {
        IntNode *newNode = new IntNode;
        newNode->data = val;
        newNode->next = topPtr;
        topPtr = newNode;
    }

    int pop() {
        if (isEmpty()) return -1;
        IntNode *temp = topPtr;
        int val = temp->data;
        topPtr = topPtr->next;
        delete temp;
        return val;
    }
};


struct CharNode {
    char data;
    CharNode *next;
};

struct CharLinkedStack {
    CharNode *topPtr;

    CharLinkedStack() { topPtr = NULL; }
    bool isEmpty() { return topPtr == NULL; }

    void push(char ch) {
        CharNode *newNode = new CharNode;
        newNode->data = ch;
        newNode->next = topPtr;
        topPtr = newNode;
    }

    char pop() {
        if (isEmpty()) return '\0';
        CharNode *temp = topPtr;
        char ch = temp->data;
        topPtr = topPtr->next;
        delete temp;
        return ch;
    }

    char peek() {
        if (isEmpty()) return '\0';
        return topPtr->data;
    }
};


void reverseAndPalindrome() {
    string str;
    cout << "Enter a string (no spaces): ";
    cin >> str;

    CharArrayStack s;
    for (int i = 0; i < (int)str.length(); i++) {
        s.push(str[i]);
    }

    string reversed = "";
    while (!s.isEmpty()) {
        reversed += s.pop();
    }

    cout << "Reversed String: " << reversed << "\n";
    if (str == reversed) {
        cout << str << "' IS a palindrome.\n";
    } else {
        cout << str << "' is NOT a palindrome.\n";
    }
}


void decimalToBinary() {
    int num;
    cout << "Enter a non-negative decimal number: ";
    cin >> num;

    if (num < 0) {
        cout << "enter a non-negative integer.\n";
        return;
    }
    if (num == 0) {
        cout << "Binary: 0\n";
        return;
    }

    IntLinkedStack s;
    int temp = num;
    while (temp > 0) {
        s.push(temp % 2);
        temp /= 2;
    }

    cout << "Binary of " << num << ": ";
    while (!s.isEmpty()) {
        cout << s.pop();
    }
    cout << "\n";
}


void evaluatePostfix() {
    string postfix;
    cout << "Enter postfix expression : ";
    cin >> postfix;

    IntArrayStack s;

    for (int i = 0; i < (int)postfix.length(); i++) {
        char ch = postfix[i];

        if (ch >= '0' && ch <= '9') {
            s.push(ch - '0');
        } else if (ch == '&' || ch == '~' || ch == '!') {
            if (s.size() < 1) {
                cout << "Invalid postfix expression.\n";
                return;
            }
            int x = s.pop();
            int res = 0;

            if (ch == '&') {
                if (x < 0) {
                    cout << "Cannot take square root of a negative number.\n";
                    return;
                }
                res = sqrt(x);
            } else if (ch == '~') {
                res = -x;
            } else if (ch == '!') {
                if (x < 0) {
                    cout << "Cannot take factorial of a negative number.\n";
                    return;
                }
                res = 1;
                for (int j = 1; j <= x; j++) {
                    res *= j;
                }
            }

            s.push(res);
        } else {
            if (s.size() < 2) {
                cout << "Invalid postfix expression.\n";
                return;
            }
            int x = s.pop();
            int y = s.pop();
            int res = 0;

            if (ch == '+') res = y + x;
            else if (ch == '-') res = y - x;
            else if (ch == '*') res = y * x;
            else if (ch == '/') {
                if (x == 0) {
                    cout << "can't divide by zero.\n";
                    return;
                }
                res = y / x;
            } else if (ch == '%') {
                if (x == 0) {
                    cout << "can't do modulo by zero.\n";
                    return;
                }
                res = y % x;
            } else {
                cout << "Unsupported operator '" << ch << "'.\n";
                return;
            }

            s.push(res);
        }
    }

    if (s.size() == 1) {
        cout << "Evaluated Result: " << s.pop() << "\n";
    } else {
        cout << "[Error] Invalid postfix expression.\n";
    }
}


int main() {
    int choice;
    do {
        cout << "\n=== Chapter-4 Lab Exercise: Applications of Stack ===\n";
        cout << "1. String Reversing & Palindrome Checking (Array-Stack)\n";
        cout << "2. Decimal to Binary Conversion (Linked List-Stack)\n";
        cout << "3. Evaluation of Postfix Expression (Array-Stack)\n";
        cout << "4. Exit\n";
        cout << "Enter your choice (1-4): ";
        cin >> choice;

        switch (choice) {
            case 1:
                reverseAndPalindrome();
                break;
            case 2:
                decimalToBinary();
                break;
            case 3:
                evaluatePostfix();
                break;
            case 4:
                cout << "\nExiting program. Goodbye!\n";
                break;
            default:
                cout << "\n[Error] Invalid choice! Please enter 1-5.\n";
        }
    } while (choice != 4);

    return 0;
}