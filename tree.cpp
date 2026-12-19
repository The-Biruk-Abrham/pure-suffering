#include <iostream>
using namespace std;

// BST Node structure
struct Node {
    int key;
    Node *left;
    Node *right;
};

Node *root = NULL;

// Helper to allocate a new node
Node* createNode(int val) {
    Node *newNode = new Node;
    newNode->key = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// 1. Insert into Binary Search Tree (no duplicate keys)
void insertBST(int val) {
    Node *newNode = createNode(val);

    if (root == NULL) {
        root = newNode;
        cout << "\n[Success] Inserted " << val << " as the root node.\n";
        return;
    }

    Node *curr = root;
    Node *parent = NULL;

    while (curr != NULL) {
        parent = curr;
        if (val < curr->key) {
            curr = curr->left;
        } else if (val > curr->key) {
            curr = curr->right;
        } else {
            cout << "\n[Info] Duplicate key " << val << " is not allowed in a BST.\n";
            delete newNode;
            return;
        }
    }

    if (val < parent->key) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }

    cout << "\n[Success] Inserted " << val << " into the BST.\n";
}

// 2. Search for a key in the BST
Node* findNode(Node *curr, int key) {
    while (curr != NULL) {
        if (curr->key == key) {
            return curr;
        } else if (key < curr->key) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return NULL;
}

// Helper to find node with maximum key in a subtree (largest in left subtree)
Node* findMaxNode(Node *curr) {
    while (curr != NULL && curr->right != NULL) {
        curr = curr->right;
    }
    return curr;
}

// 3. Delete a node from the BST (handles 0, 1, and 2 children)
Node* deleteBST(Node *curr, int key, bool &deleted) {
    if (curr == NULL) {
        return NULL;
    }

    if (key < curr->key) {
        curr->left = deleteBST(curr->left, key, deleted);
    } else if (key > curr->key) {
        curr->right = deleteBST(curr->right, key, deleted);
    } else {
        // Found target node
        deleted = true;

        // Case 1 & Case 2: 0 children or 1 child
        if (curr->left == NULL) {
            Node *temp = curr->right;
            delete curr;
            return temp;
        } else if (curr->right == NULL) {
            Node *temp = curr->left;
            delete curr;
            return temp;
        }

        // Case 3: 2 children -> copy largest value from left subtree, then delete it
        Node *maxLeft = findMaxNode(curr->left);
        curr->key = maxLeft->key;
        bool dummy = false;
        curr->left = deleteBST(curr->left, maxLeft->key, dummy);
    }

    return curr;
}

// 4a. Preorder Traversal (Parent -> Left -> Right / PLR)
void preorder(Node *curr) {
    if (curr != NULL) {
        cout << curr->key << " ";
        preorder(curr->left);
        preorder(curr->right);
    }
}

// 4b. Inorder Traversal (Left -> Parent -> Right / LPR) -> sorted order for BST
void inorder(Node *curr) {
    if (curr != NULL) {
        inorder(curr->left);
        cout << curr->key << " ";
        inorder(curr->right);
    }
}

// 4c. Postorder Traversal (Left -> Right -> Parent / LRP)
void postorder(Node *curr) {
    if (curr != NULL) {
        postorder(curr->left);
        postorder(curr->right);
        cout << curr->key << " ";
    }
}

// 5a. Count total nodes in the tree
int countNodes(Node *curr) {
    if (curr == NULL) {
        return 0;
    }
    return 1 + countNodes(curr->left) + countNodes(curr->right);
}

// 5b. Find height of the tree (empty tree = 0, single root = 1)
int getHeight(Node *curr) {
    if (curr == NULL) {
        return 0;
    }
    int leftH = getHeight(curr->left);
    int rightH = getHeight(curr->right);
    return 1 + (leftH > rightH ? leftH : rightH);
}

int main() {
    int choice;

    do {
        cout << "\n=== CHAPTER 6 LAB: BINARY SEARCH TREE MENU ===\n";
        cout << "1. Insert Node\n";
        cout << "2. Search Node\n";
        cout << "3. Delete Node\n";
        cout << "4. Preorder Traversal (PLR)\n";
        cout << "5. Inorder Traversal (LPR)\n";
        cout << "6. Postorder Traversal (LRP)\n";
        cout << "7. Tree Info (Node Count & Height)\n";
        cout << "8. Exit\n";
        cout << "Enter your choice (1-8): ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int val;
                cout << "Enter integer key to insert: ";
                cin >> val;
                insertBST(val);
                break;
            }
            case 2: {
                int key;
                cout << "Enter key to search: ";
                cin >> key;
                Node *found = findNode(root, key);
                if (found != NULL) {
                    cout << "\n[Found] Key " << found->key << " exists in the BST.\n";
                } else {
                    cout << "\n[Result] Key " << key << " was not found.\n";
                }
                break;
            }
            case 3: {
                if (root == NULL) {
                    cout << "\n[Info] Tree is empty. Nothing to delete.\n";
                } else {
                    int key;
                    cout << "Enter key to delete: ";
                    cin >> key;
                    bool deleted = false;
                    root = deleteBST(root, key, deleted);
                    if (deleted) {
                        cout << "\n[Success] Deleted key " << key << " from the BST.\n";
                    } else {
                        cout << "\n[Result] Key " << key << " not found in the BST.\n";
                    }
                }
                break;
            }
            case 4:
                if (root == NULL) {
                    cout << "\n[Info] Tree is empty.\n";
                } else {
                    cout << "\nPreorder (PLR): ";
                    preorder(root);
                    cout << "\n";
                }
                break;
            case 5:
                if (root == NULL) {
                    cout << "\n[Info] Tree is empty.\n";
                } else {
                    cout << "\nInorder (LPR): ";
                    inorder(root);
                    cout << "\n";
                }
                break;
            case 6:
                if (root == NULL) {
                    cout << "\n[Info] Tree is empty.\n";
                } else {
                    cout << "\nPostorder (LRP): ";
                    postorder(root);
                    cout << "\n";
                }
                break;
            case 7:
                cout << "\n[Tree Info] Total Nodes: " << countNodes(root)
                     << " | Height: " << getHeight(root) << "\n";
                break;
            case 8:
                cout << "\nExiting program. Good luck in your lab!\n";
                break;
            default:
                cout << "\n[Error] Invalid choice! Please select 1-8.\n";
        }
    } while (choice != 8);

    return 0;
}
