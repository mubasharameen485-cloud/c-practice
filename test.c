#include <stdio.h>
#include <stdlib.h>

// --- 1. DHANCHA (STRUCTURE) ---
enum Color { RED, BLACK };

struct Node {
    int data;
    enum Color color;
    struct Node *left, *right, *parent;
};

// --- 2. NEW HELPER FUNCTIONS ---

// Naya dabba banane ka math (Isay hamesha RED rakhte hain)
struct Node* createNode(int data) {
    struct Node* temp = (struct Node*)malloc(sizeof(struct Node));
    temp->data = data;
    temp->left = temp->right = temp->parent = NULL;
    temp->color = RED; // Naya node hamesha RED hota hai
    return temp;
}

// --- PART 2: ROTATIONS ---
void leftRotate(struct Node** root, struct Node* x) {
    struct Node* y = x->right;
    x->right = y->left;
    if (y->left != NULL) y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == NULL) *root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
}

void rightRotate(struct Node** root, struct Node* y) {
    struct Node* x = y->left;
    y->left = x->right;
    if (x->right != NULL) x->right->parent = y;
    x->parent = y->parent;
    if (y->parent == NULL) *root = x;
    else if (y == y->parent->left) y->parent->left = x;
    else y->parent->right = x;
    x->right = y;
    y->parent = x;
}

// --- PART 3: THE FIX-UP (Uncle Logic) ---
void fixUp(struct Node** root, struct Node* z) {
    while (z != *root && z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            struct Node* u = z->parent->parent->right; // Uncle
            if (u != NULL && u->color == RED) { // CASE 1
                z->parent->color = BLACK;
                u->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) { // CASE 2
                    z = z->parent;
                    leftRotate(root, z);
                }
                z->parent->color = BLACK; // CASE 3
                z->parent->parent->color = RED;
                rightRotate(root, z->parent->parent);
            }
        } else {
            struct Node* u = z->parent->parent->left; // Uncle
            if (u != NULL && u->color == RED) { // CASE 1
                z->parent->color = BLACK;
                u->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) { // CASE 2
                    z = z->parent;
                    rightRotate(root, z);
                }
                z->parent->color = BLACK; // CASE 3
                z->parent->parent->color = RED;
                leftRotate(root, z->parent->parent);
            }
        }
    }
    (*root)->color = BLACK; // Rule #2
}

// --- PART 1: BST INSERT (The Manager) ---
void insert(struct Node** root, int data) {
    struct Node* z = createNode(data);
    struct Node* y = NULL;
    struct Node* x = *root;

    // A. Normal BST Insertion (Iterative Way)
    while (x != NULL) {
        y = x;
        if (z->data < x->data) x = x->left;
        else x = x->right;
    }
    z->parent = y;
    if (y == NULL) *root = z;
    else if (z->data < y->data) y->left = z;
    else y->right = z;

    // B. Call Fix-up to balance the tree
    fixUp(root, z);
}

// --- 4. DISPLAY (In-order to verify sorted data) ---
void inorder(struct Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d(%s) ", root->data, root->color == RED ? "R" : "B");
    inorder(root->right);
}

// --- 5. MAIN ---
int main() {
    struct Node* root = NULL;

    // Data dakhil karte hain
    insert(&root, 10);
    insert(&root, 20);
    insert(&root, 30);
    insert(&root, 15);
    insert(&root, 25);

    printf("Red-Black Tree (In-order Traversal):\n");
    inorder(root);
    printf("\n");

    return 0;
}