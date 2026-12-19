#include <iostream> // Provides cin and cout for console input and output
using namespace std;  // Allows using standard names like cout/cin without std:: prefix

// Node structure for a Binary Search Tree (BST)
struct Node {
    int key;      // Stored integer value (no duplicate keys in a BST)
    Node *left;   // Pointer to left child (values strictly less than key)
    Node *right;  // Pointer to right child (values strictly greater than key)
};

// Global root pointer of the BST; NULL means the tree is initially empty
Node *root = NULL;

// Helper: allocates a new BST node and initializes its child pointers to NULL
Node* createNode(int val) {
    Node *newNode = new Node; // Dynamically allocate memory for one Node on the heap
    newNode->key = val;       // Store the requested key
    newNode->left = NULL;     // No left child yet
    newNode->right = NULL;    // No right child yet
    return newNode;           // Return the address of the new node
}

// ==========================================================
// 1. INSERT A NODE IN A BST
// ==========================================================
void insertBST(int val) {
    Node *newNode = createNode(val); // Create the new node to insert

    // Case 1: Tree is empty -> new node becomes the root
    if (root == NULL) {
        root = newNode;
        cout << "\n[Success] Inserted " << val << " as root.\n";
        return;
    }

    Node *curr = root;   // Traversal pointer starting at root
    Node *parent = NULL; // Tracks the parent of curr so we can attach newNode

    // Walk down the tree until we hit an empty spot (NULL)
    while (curr != NULL) {
        parent = curr; // Save current node as candidate parent
        if (val < curr->key) {
            curr = curr->left;  // Smaller values belong in the left subtree
        } else if (val > curr->key) {
            curr = curr->right; // Larger values belong in the right subtree
        } else {
            // Duplicate key: free the unused node and abort
            cout << "\n[Info] Duplicate key " << val << " is not allowed in a BST.\n";
            delete newNode;
            return;
        }
    }

    // Attach newNode as left or right child of parent
    if (val < parent->key) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }

    cout << "\n[Success] Inserted " << val << " into the BST.\n";
}

// ==========================================================
// HELPERS: FIND MINIMUM AND MAXIMUM NODES
// ==========================================================

// Minimum key in a subtree is always at the leftmost node
Node* findMinNode(Node *curr) {
    if (curr == NULL) return NULL;        // Guard against empty subtree
    while (curr->left != NULL) {          // Keep moving left while a left child exists
        curr = curr->left;
    }
    return curr;                          // Return pointer to smallest node
}

// Maximum key in a subtree is always at the rightmost node
Node* findMaxNode(Node *curr) {
    if (curr == NULL) return NULL;        // Guard against empty subtree
    while (curr->right != NULL) {         // Keep moving right while a right child exists
        curr = curr->right;
    }
    return curr;                          // Return pointer to largest node
}

// ==========================================================
// 2. DELETE A NODE FROM BST (4 TWO-CHILD METHODS + 0/1 CHILD)
// ==========================================================
// mode values:
//   'a' -> By Copy: largest from left subtree
//   'b' -> By Copy: smallest from right subtree
//   'c' -> By Merge: largest from left subtree (attach right subtree to left-max)
//   'd' -> By Merge: smallest from right subtree (attach left subtree to right-min)
Node* deleteBST(Node *curr, int key, char mode, bool &deleted) {
    if (curr == NULL) {
        return NULL; // Base case: key not found in this branch
    }

    // Step 1: Search for the target key
    if (key < curr->key) {
        curr->left = deleteBST(curr->left, key, mode, deleted);   // Recurse left
    } else if (key > curr->key) {
        curr->right = deleteBST(curr->right, key, mode, deleted); // Recurse right
    } else {
        // Step 2: Target node found
        deleted = true; // Signal back to caller that deletion occurred

        // Case 2a & 2b: 0 children (leaf) or 1 child
        if (curr->left == NULL) {
            Node *temp = curr->right; // Save right child (may be NULL)
            delete curr;              // Free current node's memory
            return temp;              // Reconnect parent to right child/NULL
        } else if (curr->right == NULL) {
            Node *temp = curr->left;  // Save left child
            delete curr;              // Free current node's memory
            return temp;              // Reconnect parent to left child
        }

        // Case 2c: Node has TWO children -> apply selected sub-menu strategy
        bool dummy = false; // Prevents recursive helper delete from overwriting 'deleted'

        if (mode == 'a') {
            // 2a. By Copy - largest from left
            Node *maxLeft = findMaxNode(curr->left);              // Largest in left subtree
            curr->key = maxLeft->key;                             // Copy value into curr
            curr->left = deleteBST(curr->left, maxLeft->key, mode, dummy); // Remove duplicate
        } else if (mode == 'b') {
            // 2b. By Copy - smallest from right
            Node *minRight = findMinNode(curr->right);            // Smallest in right subtree
            curr->key = minRight->key;                            // Copy value into curr
            curr->right = deleteBST(curr->right, minRight->key, mode, dummy); // Remove duplicate
        } else if (mode == 'c') {
            // 2c. By Merge - largest from left
            Node *maxLeft = findMaxNode(curr->left);              // Rightmost node of left subtree
            Node *leftSubtree = curr->left;                       // Save left child to promote
            maxLeft->right = curr->right;                         // Attach entire right subtree
            delete curr;                                          // Free deleted node
            return leftSubtree;                                   // Promote left subtree root
        } else if (mode == 'd') {
            // 2d. By Merge - smallest from right
            Node *minRight = findMinNode(curr->right);            // Leftmost node of right subtree
            Node *rightSubtree = curr->right;                     // Save right child to promote
            minRight->left = curr->left;                          // Attach entire left subtree
            delete curr;                                          // Free deleted node
            return rightSubtree;                                  // Promote right subtree root
        }
    }

    return curr; // Return unchanged (or updated) subtree pointer to parent
}

// Sub-menu for Option 2: Delete a node from BST
void deleteMenu() {
    if (root == NULL) {
        cout << "\n[Info] Tree is empty. Nothing to delete.\n";
        return;
    }

    char subChoice;
    do {
        cout << "\n--- Delete a node from BST ---\n";
        cout << "a. By Copy - largest from left\n";
        cout << "b. By Copy - smallest from right\n";
        cout << "c. By Merge - largest from left\n";
        cout << "d. By Merge - smallest from right\n";
        cout << "e. Return to Main Menu\n";
        cout << "Enter choice (a-e): ";
        cin >> subChoice;

        // Normalize uppercase input (e.g., 'A' -> 'a')
        if (subChoice >= 'A' && subChoice <= 'Z') {
            subChoice = subChoice + ('a' - 'A');
        }

        if (subChoice == 'e') {
            break; // Exit sub-menu back to main menu
        }

        if (subChoice < 'a' || subChoice > 'd') {
            cout << "\n[Error] Invalid choice! Enter a-e.\n";
            continue;
        }

        int key;
        cout << "Enter key to delete: ";
        cin >> key;

        bool deleted = false;
        root = deleteBST(root, key, subChoice, deleted); // Update root in case root was deleted

        if (deleted) {
            cout << "\n[Success] Key " << key << " deleted.\n";
        } else {
            cout << "\n[Result] Key " << key << " not found in the BST.\n";
        }
    } while (true);
}

// ==========================================================
// 3. TRAVERSE IN THE TREE
// ==========================================================

// 3a. Inorder Traversal: Left -> Root -> Right (sorted order for BST)
void inorder(Node *curr) {
    if (curr != NULL) {
        inorder(curr->left);   // Visit left subtree
        cout << curr->key << " "; // Visit current node
        inorder(curr->right);  // Visit right subtree
    }
}

// 3b. Preorder Traversal: Root -> Left -> Right
void preorder(Node *curr) {
    if (curr != NULL) {
        cout << curr->key << " "; // Visit current node
        preorder(curr->left);   // Visit left subtree
        preorder(curr->right);  // Visit right subtree
    }
}

// 3c. Postorder Traversal: Left -> Right -> Root
void postorder(Node *curr) {
    if (curr != NULL) {
        postorder(curr->left);  // Visit left subtree
        postorder(curr->right); // Visit right subtree
        cout << curr->key << " "; // Visit current node
    }
}

// Sub-menu for Option 3: Traverse in the tree
void traversalMenu() {
    if (root == NULL) {
        cout << "\n[Info] Tree is empty.\n";
        return;
    }

    char subChoice;
    do {
        cout << "\n--- Traverse in the tree ---\n";
        cout << "a. In order traversal\n";
        cout << "b. Pre order traversal\n";
        cout << "c. Post order traversal\n";
        cout << "d. Return to Main Menu\n";
        cout << "Enter choice (a-d): ";
        cin >> subChoice;

        if (subChoice >= 'A' && subChoice <= 'Z') {
            subChoice = subChoice + ('a' - 'A');
        }

        switch (subChoice) {
            case 'a':
                cout << "Inorder: ";
                inorder(root);
                cout << "\n";
                break;
            case 'b':
                cout << "Preorder: ";
                preorder(root);
                cout << "\n";
                break;
            case 'c':
                cout << "Postorder: ";
                postorder(root);
                cout << "\n";
                break;
            case 'd':
                break;
            default:
                cout << "\n[Error] Invalid choice! Enter a-d.\n";
        }
    } while (subChoice != 'd');
}

// ==========================================================
// 4. FINDING MAXIMUM AND MINIMUM
// ==========================================================
void findMinMaxMenu() {
    if (root == NULL) {
        cout << "\n[Info] Tree is empty. No minimum or maximum.\n";
        return;
    }

    Node *minNode = findMinNode(root); // Leftmost node has smallest key
    Node *maxNode = findMaxNode(root); // Rightmost node has largest key

    cout << "\nMinimum value in BST: " << minNode->key << "\n";
    cout << "Maximum value in BST: " << maxNode->key << "\n";
}

// ==========================================================
// 5. SEARCH FOR A NODE
// ==========================================================
Node* searchBST(Node *curr, int key) {
    while (curr != NULL) { // Loop until key is found or we fall off the tree
        if (curr->key == key) {
            return curr;        // Match found
        } else if (key < curr->key) {
            curr = curr->left;  // Search left subtree
        } else {
            curr = curr->right; // Search right subtree
        }
    }
    return NULL; // Key not present
}

// ==========================================================
// 6. FINDING THE SIZE, HEIGHT, AND LEVEL OF THE TREE
// ==========================================================

// Total number of nodes in the tree (size)
int getSize(Node *curr) {
    if (curr == NULL) return 0; // Empty subtree contributes 0 nodes
    return 1 + getSize(curr->left) + getSize(curr->right); // Current + left + right
}

// Height of the tree (empty = 0, single root = 1; matches level-based definition)
int getHeight(Node *curr) {
    if (curr == NULL) return 0; // Empty subtree has height 0
    int leftH = getHeight(curr->left);
    int rightH = getHeight(curr->right);
    return 1 + (leftH > rightH ? leftH : rightH); // 1 + deeper subtree height
}

// Level of a specific node (root is level 1; returns -1 if not found)
int getNodeLevel(Node *curr, int key, int level) {
    if (curr == NULL) return -1;          // Key not in this branch
    if (curr->key == key) return level;   // Found at current level

    if (key < curr->key) {
        return getNodeLevel(curr->left, key, level + 1);  // Go left, level + 1
    } else {
        return getNodeLevel(curr->right, key, level + 1); // Go right, level + 1
    }
}

void treeStatsMenu() {
    int size = getSize(root);
    int height = getHeight(root); // Maximum level of a node in the tree

    cout << "\n--- Tree Size, Height, and Level ---\n";
    cout << "Size (number of nodes): " << size << "\n";
    cout << "Height (max level): " << height << "\n";

    if (root == NULL) {
        cout << "Tree is empty, so no node levels exist.\n";
        return;
    }

    int key;
    cout << "Enter a key to find its level (root = level 1): ";
    cin >> key;

    int level = getNodeLevel(root, key, 1);
    if (level != -1) {
        cout << "Level of node " << key << ": " << level << "\n";
    } else {
        cout << "Node " << key << " not found in the BST.\n";
    }
}

// ==========================================================
// MAIN MENU
// ==========================================================
int main() {
    int choice;

    do {
        cout << "\n================ Chapter 6 Lab Exercise (BST) ================\n";
        cout << "1. Insert a node in a BST\n";
        cout << "2. Delete a node from BST\n";
        cout << "3. Traverse in the tree\n";
        cout << "4. Finding Maximum and Minimum\n";
        cout << "5. Search for a node\n";
        cout << "6. Finding the size, height and level of the tree\n";
        cout << "7. Exit\n";
        cout << "Enter your choice (1-7): ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int val;
                cout << "Enter key to insert: ";
                cin >> val;
                insertBST(val);
                break;
            }
            case 2:
                deleteMenu(); // Opens sub-menu a-e
                break;
            case 3:
                traversalMenu(); // Opens sub-menu a-d
                break;
            case 4:
                findMinMaxMenu(); // Prints min and max keys
                break;
            case 5: {
                int key;
                cout << "Enter key to search: ";
                cin >> key;
                Node *found = searchBST(root, key);
                if (found != NULL) {
                    cout << "\n[Found] Node with key " << found->key << " exists in the BST.\n";
                } else {
                    cout << "\n[Result] Node with key " << key << " not found.\n";
                }
                break;
            }
            case 6:
                treeStatsMenu(); // Prints size, height, and queried node level
                break;
            case 7:
                cout << "\nExiting program. Good luck on your lab test!\n";
                break;
            default:
                cout << "\n[Error] Invalid choice! Enter 1-7.\n";
        }
    } while (choice != 7);

    return 0;
}
