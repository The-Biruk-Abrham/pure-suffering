#include <iostream>
#include <string>
using namespace std;

const int MAX_SIZE = 5; 


struct CharNode {
    char data;
    CharNode *next;
};

struct CharLinkedStack {
    CharNode *topPtr;

    CharLinkedStack() {
        topPtr = NULL;
    }

    bool isEmpty() {
        return topPtr == NULL;
    }

    void push(char ch) {
        CharNode *newNode = new CharNode;
        newNode->data = ch;
        newNode->next = topPtr;
        topPtr = newNode;
    }

    char pop() {
        if (isEmpty()) {
            return '\0';
        }
        CharNode *temp = topPtr;
        char ch = temp->data;
        topPtr = topPtr->next;
        delete temp;
        return ch;
    }

    char peek() {
        if (isEmpty()) {
            return '\0';
        }
        return topPtr->data;
    }
};

int precedence(char op) {
    if (op == '*' || op == '/' || op == '%') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

void infixToPostfixMenu() {
    string infix;
    cout << "\n--- 1. Infix to Postfix (Linked List Stack) ---\n";
    cout << "Enter infix expression (no spaces, e.g., a+b*c+(d*e+f)*g): ";
    cin >> infix;

    CharLinkedStack s;
    string postfix = "";

    for (int i = 0; i < (int)infix.length(); i++) {
        char ch = infix[i];

        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9')) {
            postfix += ch;
        } else if (ch == '(') {
            s.push(ch);
        } else if (ch == ')') {
            while (!s.isEmpty() && s.peek() != '(') {
                postfix += s.pop();
            }
            if (!s.isEmpty() && s.peek() == '(') {
                s.pop(); // Discard '('
            }
        } else {
            while (!s.isEmpty() && s.peek() != '(' && precedence(s.peek()) >= precedence(ch)) {
                postfix += s.pop();
            }
            s.push(ch);
        }
    }

    while (!s.isEmpty()) {
        if (s.peek() != '(') {
            postfix += s.pop();
        } else {
            s.pop();
        }
    }

    cout << "Postfix expression: " << postfix << "\n";
}


struct ArrayCircularQueue {
    int arr[MAX_SIZE];
    int front;
    int rear;
    int count;

    ArrayCircularQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    bool isFull() {
        return count == MAX_SIZE;
    }

    bool isEmpty() {
        return count == 0;
    }

    void enqueue(int val) {
        if (isFull()) {
            cout << "\n[Overflow] Circular Array Queue is FULL! Cannot enqueue " << val << ".\n";
            return;
        }
        rear = (rear + 1) % MAX_SIZE;
        arr[rear] = val;
        count++;
        cout << "\nEnqueued " << val << " into Circular Array Queue.\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "\nCircular Array Queue is EMPTY! Cannot dequeue.\n";
            return;
        }
        int removed = arr[front];
        front = (front + 1) % MAX_SIZE;
        count--;
        cout << "\nDequeued " << removed << " from Circular Array Queue.\n";
    }

    void display() {
        if (isEmpty()) {
            cout << "\nCircular Array Queue is empty.\n";
            return;
        }
        cout << "\n--- Circular Array Queue (Front to Rear) ---\n";
        for (int i = 0; i < count; i++) {
            int idx = (front + i) % MAX_SIZE;
            cout << arr[idx] << (i < count - 1 ? " -> " : "");
        }
        cout << "\n--------------------------------------------\n";
    }
};

void circularArrayQueueMenu() {
    ArrayCircularQueue q;
    int op;

    do {
        cout << "\n--- 2. Circular Queue (Array, Max Size = " << MAX_SIZE << ") ---\n";
        cout << "1. Enqueue\n";
        cout << "2. Dequeue\n";
        cout << "3. Display\n";
        cout << "4. Back to Main Menu\n";
        cout << "Enter choice (1-4): ";
        cin >> op;

        switch (op) {
            case 1: {
                int val;
                cout << "Enter value to enqueue: ";
                cin >> val;
                q.enqueue(val);
                break;
            }
            case 2:
                q.dequeue();
                break;
            case 3:
                q.display();
                break;
            case 4:
                break;
            default:
                cout << "\n[Error] Invalid choice! Enter 1-4.\n";
        }
    } while (op != 4);
}


struct DLLNode {
    int data;
    DLLNode *next;
    DLLNode *prev;
};

struct DoublyLinkedQueue {
    DLLNode *front;
    DLLNode *rear;
    int count;

    DoublyLinkedQueue() {
        front = NULL;
        rear = NULL;
        count = 0;
    }

    bool isFull() {
        return count >= MAX_SIZE;
    }

    bool isEmpty() {
        return front == NULL;
    }

    void enqueue(int val) {
        if (isFull()) {
            cout << "\n[Overflow] Doubly Linked Queue reached max capacity (" << MAX_SIZE << ")! Cannot enqueue " << val << ".\n";
            return;
        }
        DLLNode *newNode = new DLLNode;
        newNode->data = val;
        newNode->next = NULL;
        newNode->prev = rear;

        if (isEmpty()) {
            front = newNode;
            rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        count++;
        cout << "\n[Success] Enqueued " << val << " at rear of Doubly Linked Queue.\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "\n[Underflow] Doubly Linked Queue is EMPTY! Cannot dequeue.\n";
            return;
        }
        DLLNode *temp = front;
        int removed = temp->data;

        if (front == rear) {
            front = NULL;
            rear = NULL;
        } else {
            front = front->next;
            front->prev = NULL;
        }
        delete temp;
        count--;
        cout << "\n[Success] Dequeued " << removed << " from front of Doubly Linked Queue.\n";
    }

    void display() {
        if (isEmpty()) {
            cout << "\n[Info] Doubly Linked Queue is empty.\n";
            return;
        }
        cout << "\n--- Doubly Linked Queue (Front to Rear) ---\n";
        DLLNode *curr = front;
        while (curr != NULL) {
            cout << curr->data << (curr->next != NULL ? " <-> " : "");
            curr = curr->next;
        }
        cout << "\n-------------------------------------------\n";
    }
};

void doublyLinkedQueueMenu() {
    DoublyLinkedQueue q;
    int op;

    do {
        cout << "\n--- 3. Queue (Doubly Linked List, Cap = " << MAX_SIZE << ") ---\n";
        cout << "1. Enqueue\n";
        cout << "2. Dequeue\n";
        cout << "3. Display\n";
        cout << "4. Back to Main Menu\n";
        cout << "Enter choice (1-4): ";
        cin >> op;

        switch (op) {
            case 1: {
                int val;
                cout << "Enter value to enqueue: ";
                cin >> val;
                q.enqueue(val);
                break;
            }
            case 2:
                q.dequeue();
                break;
            case 3:
                q.display();
                break;
            case 4:
                break;
            default:
                cout << "\n[Error] Invalid choice! Enter 1-4.\n";
        }
    } while (op != 4);
}


struct PersonNode {
    string name;
    int age;
    PersonNode *next;
};

struct AgePriorityQueue {
    PersonNode *head; 

    AgePriorityQueue() {
        head = NULL;
    }

    bool isEmpty() {
        return head == NULL;
    }

    
    void enqueue(const string& personName, int personAge) {
        PersonNode *newNode = new PersonNode;
        newNode->name = personName;
        newNode->age = personAge;
        newNode->next = NULL;

        if (isEmpty() || personAge > head->age) {
            newNode->next = head;
            head = newNode;
        } else {
            PersonNode *curr = head;
            while (curr->next != NULL && curr->next->age >= personAge) {
                curr = curr->next;
            }
            newNode->next = curr->next;
            curr->next = newNode;
        }

        cout << "\n[Success] Added " << personName << " (Age: " << personAge << ") to Priority Queue.\n";
    }

    void dequeueHighestPriority() {
        if (isEmpty()) {
            cout << "\n[Underflow] Priority Queue is EMPTY! No person to serve.\n";
            return;
        }
        PersonNode *temp = head;
        head = head->next;
        cout << "\n[Served] Highest-priority person dequeued: " << temp->name
             << " (Age: " << temp->age << ")\n";
        delete temp;
    }

    void display() {
        if (isEmpty()) {
            cout << "\n[Info] Priority Queue is empty.\n";
            return;
        }
        cout << "\n--- Priority Queue (Highest Age First) ---\n";
        PersonNode *curr = head;
        int rank = 1;
        while (curr != NULL) {
            cout << rank++ << ". Name: " << curr->name << " | Age: " << curr->age << "\n";
            curr = curr->next;
        }
        cout << "------------------------------------------\n";
    }
};

void priorityQueueMenu() {
    AgePriorityQueue pq;
    int op;

    do {
        cout << "\n--- 4. Priority Queue (Highest Age = Highest Priority) ---\n";
        cout << "1. Insert Person (Name & Age)\n";
        cout << "2. Serve / Dequeue Highest Priority Person\n";
        cout << "3. Display Queue\n";
        cout << "4. Back to Main Menu\n";
        cout << "Enter choice (1-4): ";
        cin >> op;

        switch (op) {
            case 1: {
                string name;
                int age;
                cout << "Enter person's name: ";
                cin >> name;
                cout << "Enter person's age: ";
                cin >> age;
                if (age < 0) {
                    cout << "\n[Error] Age cannot be negative.\n";
                } else {
                    pq.enqueue(name, age);
                }
                break;
            }
            case 2:
                pq.dequeueHighestPriority();
                break;
            case 3:
                pq.display();
                break;
            case 4:
                break;
            default:
                cout << "\n[Error] Invalid choice! Enter 1-4.\n";
        }
    } while (op != 4);
}


int main() {
    int choice;

    do {
        cout << "\n================ LAB DATA STRUCTURES MENU ================\n";
        cout << "1. Infix to Postfix Conversion (Linked List Stack)\n";
        cout << "2. Circular Queue Using Array (Enqueue/Dequeue/Overflow/Underflow)\n";
        cout << "3. Queue Using Doubly Linked List (Enqueue/Dequeue/Overflow/Underflow)\n";
        cout << "4. Priority Queue by Age (Highest Age = Highest Priority)\n";
        cout << "5. Exit\n";
        cout << "Enter your choice (1-5): ";
        cin >> choice;

        switch (choice) {
            case 1:
                infixToPostfixMenu();
                break;
            case 2:
                circularArrayQueueMenu();
                break;
            case 3:
                doublyLinkedQueueMenu();
                break;
            case 4:
                priorityQueueMenu();
                break;
            case 5:
                cout << "\nExiting program. Good luck!\n";
                break;
            default:
                cout << "\n[Error] Invalid choice! Please enter 1-5.\n";
        }
    } while (choice != 5);

    return 0;
}