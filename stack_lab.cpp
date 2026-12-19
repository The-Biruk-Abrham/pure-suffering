#include <iostream>
#include <string>
using namespace std;

const int MAX_STACK = 100;

// ==========================================
// 1. ARRAY-BASED STACK (For Options 1 & 3)
// ==========================================

// Character Array Stack (String Reversing & Palindrome)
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

// Integer Array Stack (Postfix Evaluation)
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

// ==========================================
// 2. LINKED LIST-BASED STACK (For Options 2 & 4)
// ==========================================

// Integer Linked List Stack (Decimal to Binary)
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

// Character Linked List Stack (Infix to Postfix)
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

// ==========================================
// 3. MENU APPLICATION FUNCTIONS
// ==========================================

// Option 1: String Reversing & Palindrome Checking (Array-Stack)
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
        cout << "Palindrome Check: '" << str << "' IS a palindrome.\n";
    } else {
        cout << "Palindrome Check: '" << str << "' is NOT a palindrome.\n";
    }
}

// Option 2: Decimal to Binary Conversion (Linked List-Stack)
void decimalToBinary() {
    int num;
    cout << "Enter a non-negative decimal number: ";
    cin >> num;

    if (num < 0) {
        cout << "[Error] Please enter a non-negative integer.\n";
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