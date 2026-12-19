#include <iostream>
using namespace std;

struct Node {
    int key;
    Node *left;
    Node *right;
};

Node *root = NULL;


Node* createNode (int val) {
    Node *newNode = new Node;
    newNode->key = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void insertBST(int val){
    Node *newNode = createNode(val);


    if (root == NULL) {
        root = newNode;
        cout << "\nInserted " << val << " as the root node.\n";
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

    cout << "\nInserted successfuly.\n";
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