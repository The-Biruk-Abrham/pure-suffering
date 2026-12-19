#include <iostream>
#include <string>
using namespace std;


struct customer {
    int id;
    string name;
    customer *next;
};


customer *start = NULL;


customer* createNode() {
    customer *p = new customer;
    cout << "Enter customer ID: ";
    cin >> p->id;
    cout << "Enter customer name: ";
    cin >> p->name;
    p->next = NULL;
    return p;
}


customer* getLastNode() {
    if (start == NULL) {
        return NULL;
    }
    customer *temp = start;
    while (temp->next != start) {
        temp = temp->next;
    }
    return temp;
}


void insert_beg(customer *p) {
    if (start == NULL) {
        start = p;
        p->next = start; 
    } else {
        customer *last = getLastNode();
        p->next = start;
        last->next = p;  
        start = p;
    }
    cout << "\nCustomer inserted at the beginning!\n";
}


void insert_middle(int pos, customer *p) {
    if (pos <= 1 || start == NULL) {
        insert_beg(p);
        return;
    }

    customer *curr = start;
    int count = 1;

    
    while (count < pos - 1 && curr->next != start) {
        curr = curr->next;
        count++;
    }

    if (count < pos - 1) {
        cout << "\nPosition out of range!\n";
        delete p;
        return;
    }

    p->next = curr->next;
    curr->next = p;
    cout << "\n[Success] Customer inserted at position " << pos << "!\n";
}


void del_end() {
    if (start == NULL) {
        cout << "\n[Error] The customer list is empty!\n";
        return;
    }

    
    if (start->next == start) {
        delete start;
        start = NULL;
        cout << "\n[Success] Last remaining customer deleted!\n";
        return;
    }

    
    customer *prev = start;
    while (prev->next->next != start) {
        prev = prev->next;
    }

    customer *last = prev->next;
    prev->next = start; 
    delete last;
    cout << "\n[Success] Last customer deleted!\n";
}


void search_by_id(int targetID) {
    if (start == NULL) {
        cout << "\nThe customer list is empty. Nothing to search!\n";
        return;
    }

    customer *curr = start;
    int position = 1;
    bool found = false;

    do {
        if (curr->id == targetID) {
            cout << "\nCustomer located at Node " << position << "!\n";
            cout << "  ID:   " << curr->id << "\n";
            cout << "  Name: " << curr->name << "\n";
            cout << "------------------------------\n";
            found = true;
            break;
        }
        curr = curr->next;
        position++;
    } while (curr != start);

    if (!found) {
        cout << "\n[Result] Customer with ID " << targetID << " was not found.\n";
    }
}


void display_backward() {
    if (start == NULL) {
        cout << "\n[Info] The customer list is empty!\n";
        return;
    }

    customer *curr = getLastNode();
    cout << "\n--- CUSTOMER LIST (BACKWARD) ---\n";
    int index = 1;

    while (true) {
        cout << "Node from end (" << index++ << "):\n";
        cout << "  ID:   " << curr->id << "\n";
        cout << "  Name: " << curr->name << "\n";
        cout << "------------------------------\n";

        if (curr == start) {
            break;
        }

        
        customer *prev = start;
        while (prev->next != curr) {
            prev = prev->next;
        }
        curr = prev;
    }
}


int main() {
    int choice;
    do {
        cout << "\n=== CIRCULAR LINKED LIST MENU ===\n";
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at Middle (Position)\n";
        cout << "3. Delete at End\n";
        cout << "4. Search by ID\n";
        cout << "5. Display Backward\n";
        cout << "6. Exit\n";
        cout << "Enter your choice (1-6): ";
        cin >> choice;

        switch (choice) {
            case 1: {
                customer *p = createNode();
                insert_beg(p);
                break;
            }
            case 2: {
                int pos;
                cout << "Enter the position to insert at: ";
                cin >> pos;
                customer *p = createNode();
                insert_middle(pos, p);
                break;
            }
            case 3:
                del_end();
                break;
            case 4: {
                int targetID;
                cout << "Enter customer ID to search: ";
                cin >> targetID;
                search_by_id(targetID);
                break;
            }
            case 5:
                display_backward();
                break;
            case 6:
                cout << "\nExiting program. Goodbye!\n";
                break;
            default:
                cout << "\n[Error] Invalid choice! Please enter a number from 1 to 6.\n";
        }
    } while (choice != 6);

    return 0;
}