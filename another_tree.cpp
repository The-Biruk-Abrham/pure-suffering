#include <iostream>
using namespace std;

// Deletion strategy options for nodes with two children:
// 1 = Copy from Left   (largest in left subtree)
// 2 = Copy from Right  (smallest in right subtree)
// 3 = Merge Left       (attach right subtree to max of left subtree, promote left)
// 4 = Merge Right      (attach left subtree to min of right subtree, promote right)
enum DeleteMethod {
    COPY_LEFT = 1,
    COPY_RIGHT = 2,
    MERGE_LEFT = 3,
    MERGE_RIGHT = 4
};

struct Node {
    int key;
    Node *left;
    Node *right;
};

Node *root = NULL;

Node* createNode(int val) {
    Node *newNode = new Node;
    newNode->key = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// 1. Insert into BST (no duplicates)
void insertBST(int val) {
    Node *newNode = createNode(val);

    if (root == NULL) {
        root = newNode;
        cout << "\n[Success] Inserted " << val << " as root.\n";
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

// 2. Search for a key in BST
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

// Helper: largest key node in a subtree (rightmost node)
Node* findMaxNode(Node *curr) {
    while (curr != NULL && curr->right != NULL) {
        curr = curr->right;
    }
    return curr;
}

// Helper: smallest key node in a subtree (leftmost node)
Node* findMinNode(Node *curr) {
    while (curr != NULL && curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

// 3. Delete node from BST supporting 0 children, 1 child, and all 4 two-child methods
Node* deleteBST(Node *curr, int key, int method, bool &deleted) {
    if (curr == NULL) {
        return NULL;
    }

    if (key < curr->key) {
        curr->left = deleteBST(curr->left, key, method, deleted);
    } else if (key > curr->key) {
        curr->right = deleteBST(curr->right, key, method, deleted);
    } else {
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

        // Case 3: Node has TWO children
        bool dummy = false;
        if (method == COPY_LEFT) {
            Node *maxLeft = findMaxNode(curr->left);
            curr->key = maxLeft->key;
            curr->left = deleteBST(curr->left, maxLeft->key, method, dummy);
        } else if (method == COPY_RIGHT) {
            Node *minRight = findMinNode(curr->right);
            curr->key = minRight->key;
            curr->right = deleteBST(curr->right, minRight->key, method, dummy);
        } else if (method == MERGE_LEFT) {
            Node *maxLeft = findMaxNode(curr->left);
            Node *leftSubtree = curr->left;
            maxLeft->right = curr->right; // Attach right subtree to max of left subtree
            delete curr;
            return leftSubtree;           // Promote left child
        } else if (method == MERGE_RIGHT) {
            Node *minRight = findMinNode(curr->right);
            Node *rightSubtree = curr->right;
            minRight->left = curr->left;  // Attach left subtree to min of right subtree
            delete curr;
            return rightSubtree;          // Promote right child
        }
    }

    return curr;
}

// 4. Traversals
void preorder(Node *curr) {
    if (curr != NULL) {
        cout << curr->key << " ";
        preorder(curr->left);
        preorder(curr->right);
    }
}

void inorder(Node *curr) {
    if (curr != NULL) {
        inorder(curr->left);
        cout << curr->key << " ";
        inorder(curr->right);
    }
}

void postorder(Node *curr) {
    if (curr != NULL) {
        postorder(curr->left);
        postorder(curr->right);
        cout << curr->key << " ";
    }
}

// 5. Auxiliary functions
int countNodes(Node *curr) {
    if (curr == NULL) return 0;
    return 1 + countNodes(curr->left) + countNodes(curr->right);
}

int getHeight(Node *curr) {
    if (curr == NULL) return 0;
    int lh = getHeight(curr->left);
    int rh = getHeight(curr->right);
    return 1 + (lh > rh ? lh : rh);
}

string methodName(int method) {
    if (method == COPY_LEFT) return "Copy from Left (Max in Left Subtree)";
    if (method == COPY_RIGHT) return "Copy from Right (Min in Right Subtree)";
    if (method == MERGE_LEFT) return "Merge Left (Attach Right to Left-Max)";
    return "Merge Right (Attach Left to Right-Min)";
}

int main() {
    int choice;

    do {
        cout << "\n================ BST LAB MENU ================\n";
        cout << "1. Insert Node\n";
        cout << "2. Search Node\n";
        cout << "3. Delete Node (Choose 1 of 4 Two-Child Methods)\n";
        cout << "4. Preorder Traversal (PLR)\n";
        cout << "5. Inorder Traversal (LPR)\n";
        cout << "6. Postorder Traversal (LRP)\n";
        cout << "7. Tree Info (Count & Height)\n";
        cout << "8. Exit\n";
        cout << "Enter choice (1-8): ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int val;
                cout << "Enter key to insert: ";
                cin >> val;
                insertBST(val);
                break;
            }
            case 2: {
                int key;
                cout << "Enter key to search: ";
                cin >> key;
                if (findNode(root, key) != NULL) {
                    cout << "\n[Found] Key " << key << " exists in the BST.\n";
                } else {
                    cout << "\n[Result] Key " << key << " not found.\n";
                }
                break;
            }
            case 3: {
                if (root == NULL) {
                    cout << "\n[Info] Tree is empty.\n";
                } else {
                    int key, method;
                    cout << "Enter key to delete: ";
                    cin >> key;
                    cout << "Select two-child deletion method:\n";
                    cout << "  1. Copy from Left (largest in left subtree)\n";
                    cout << "  2. Copy from Right (smallest in right subtree)\n";
                    cout << "  3. Merge Left (attach right subtree to left-max)\n";
                    cout << "  4. Merge Right (attach left subtree to right-min)\n";
                    cout << "Choice (1-4): ";
                    cin >> method;

                    if (method < 1 || method > 4) {
                        cout << "\n[Error] Invalid deletion method!\n";
                        break;
                    }

                    bool deleted = false;
                    root = deleteBST(root, key, method, deleted);
                    if (deleted) {
                        cout << "\n[Success] Deleted " << key << " using [" << methodName(method) << "].\n";
                    } else {
                        cout << "\n[Result] Key " << key << " not found.\n";
                    }
                }
                break;
            }
            case 4:
                if (root == NULL) cout << "\n[Info] Tree is empty.\n";
                else {
                    cout << "\nPreorder (PLR): ";
                    preorder(root);
                    cout << "\n";
                }
                break;
            case 5:
                if (root == NULL) cout << "\n[Info] Tree is empty.\n";
                else {
                    cout << "\nInorder (LPR): ";
                    inorder(root);
                    cout << "\n";
                }
                break;
            case 6:
                if (root == NULL) cout << "\n[Info] Tree is empty.\n";
                else {
                    cout << "\nPostorder (LRP): ";
                    postorder(root);
                    cout << "\n";
                }
                break;
            case 7:
                cout << "\n[Tree Info] Nodes: " << countNodes(root)
                     << " | Height: " << getHeight(root) << "\n";
                break;
            case 8:
                cout << "\nExiting program. Good luck in your lab!\n";
                break;
            default:
                cout << "\n[Error] Invalid choice! Enter 1-8.\n";
        }
    } while (choice != 8);

    return 0;
}
