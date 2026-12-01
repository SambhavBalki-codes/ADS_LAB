
#include <bits/stdc++.h>
using namespace std;

enum Color { RED, BLACK };

struct Node {
    int data;
    Color color;
    Node *left, *right, *parent;

    Node(int val, Color c) {
        data = val;
        color = c;
        left = right = parent = NULL;
    }
};

Node* NIL = new Node(0, BLACK);

// Left Rotation
void leftRotate(Node* &root, Node* x) {
    Node* y = x->right;
    x->right = y->left;

    if (y->left != NIL)
        y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == NIL)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;
}

// Right Rotation
void rightRotate(Node* &root, Node* y) {
    Node* x = y->left;
    y->left = x->right;

    if (x->right != NIL)
        x->right->parent = y;

    x->parent = y->parent;

    if (y->parent == NIL)
        root = x;
    else if (y == y->parent->right)
        y->parent->right = x;
    else
        y->parent->left = x;

    x->right = y;
    y->parent = x;
}

// Search
Node* search(Node* root, int key) {
    if (root == NIL || root->data == key)
        return root;

    if (key < root->data)
        return search(root->left, key);

    return search(root->right, key);
}

// Insertion Fix
void fixInsert(Node* &root, Node* x) {
    while (x->parent->color == RED) {
        if (x->parent == x->parent->parent->left) {
            Node* u = x->parent->parent->right;

            if (u->color == RED) {
                x->parent->color = BLACK;
                u->color = BLACK;
                x->parent->parent->color = RED;
                x = x->parent->parent;
            }
            else {
                if (x == x->parent->right) {
                    x = x->parent;
                    leftRotate(root, x);
                }

                x->parent->color = BLACK;
                x->parent->parent->color = RED;
                rightRotate(root, x->parent->parent);
            }
        }
        else {
            Node* u = x->parent->parent->left;

            if (u->color == RED) {
                x->parent->color = BLACK;
                u->color = BLACK;
                x->parent->parent->color = RED;
                x = x->parent->parent;
            }
            else {
                if (x == x->parent->left) {
                    x = x->parent;
                    rightRotate(root, x);
                }

                x->parent->color = BLACK;
                x->parent->parent->color = RED;
                leftRotate(root, x->parent->parent);
            }
        }
    }

    root->color = BLACK;
}

// Insertion
void insert(Node* &root, int key) {
    Node* x = new Node(key, RED);
    x->left = x->right = NIL;

    Node* p = NIL;
    Node* curr = root;

    while (curr != NIL) {
        p = curr;

        if (key < curr->data)
            curr = curr->left;
        else if (key > curr->data)
            curr = curr->right;
        else {
            delete x;
            return;
        }
    }

    x->parent = p;

    if (p == NIL)
        root = x;
    else if (key < p->data)
        p->left = x;
    else
        p->right = x;

    fixInsert(root, x);
}

// Minimum Node
Node* findMin(Node* root) {
    while (root->left != NIL)
        root = root->left;

    return root;
}

// Replace Subtree
void transplant(Node* &root, Node* u, Node* v) {
    if (u->parent == NIL)
        root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;

    v->parent = u->parent;
}

// Deletion Fix
void fixDelete(Node* &root, Node* x) {
    while (x != root && x->color == BLACK) {
        if (x == x->parent->left) {
            Node* w = x->parent->right;

            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(root, x->parent);
                w = x->parent->right;
            }

            if (w->left->color == BLACK &&
                w->right->color == BLACK) {
                w->color = RED;
                x = x->parent;
            }
            else {
                if (w->right->color == BLACK) {
                    w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(root, w);
                    w = x->parent->right;
                }

                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;

                leftRotate(root, x->parent);
                x = root;
            }
        }
        else {
            Node* w = x->parent->left;

            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(root, x->parent);
                w = x->parent->left;
            }

            if (w->right->color == BLACK &&
                w->left->color == BLACK) {
                w->color = RED;
                x = x->parent;
            }
            else {
                if (w->left->color == BLACK) {
                    w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(root, w);
                    w = x->parent->left;
                }

                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;

                rightRotate(root, x->parent);
                x = root;
            }
        }
    }

    x->color = BLACK;
}

// Deletion
void deleteNode(Node* &root, int key) {
    Node* z = search(root, key);

    if (z == NIL) return;

    Node* y = z;
    Node* x;
    Color oldColor = y->color;

    if (z->left == NIL) {
        x = z->right;
        transplant(root, z, z->right);
    }
    else if (z->right == NIL) {
        x = z->left;
        transplant(root, z, z->left);
    }
    else {
        y = findMin(z->right);
        oldColor = y->color;
        x = y->right;

        if (y->parent == z)
            x->parent = y;
        else {
            transplant(root, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }

        transplant(root, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    delete z;

    if (oldColor == BLACK)
        fixDelete(root, x);

    NIL->parent = NIL;
}

// Inorder
void inorder(Node* root) {
    if (root == NIL) return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Preorder with Colors
void preorder(Node* root) {
    if (root == NIL) return;

    cout << root->data << "("
         << (root->color == RED ? "R" : "B") << ") ";

    preorder(root->left);
    preorder(root->right);
}

// Level Order
void levelOrder(Node* root) {
    if (root == NIL) return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* x = q.front();
        q.pop();

        cout << x->data << "("
             << (x->color == RED ? "R" : "B") << ") ";

        if (x->left != NIL)
            q.push(x->left);

        if (x->right != NIL)
            q.push(x->right);
    }
}

// Main
int main() {
    int n;
    cin >> n;

    Node* root = NIL;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        insert(root, x);
    }

    cout << "Preorder: ";
    preorder(root);
    cout << endl;

    return 0;
}
