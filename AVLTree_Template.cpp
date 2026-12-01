
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data, height;
    Node *left, *right;

    Node(int val) {
        data = val;
        height = 1;
        left = right = NULL;
    }
};

// Returns Height of a Node
int getHeight(Node* root) {
    if (root == NULL) return 0;
    return root->height;
}

// Returns Balance Factor of a Node
int getBalance(Node* root) {
    if (root == NULL) return 0;

    return getHeight(root->left) -
           getHeight(root->right);
}

// Updates Height of a Node
void updateHeight(Node* root) {
    root->height = 1 + max(getHeight(root->left),
                           getHeight(root->right));
}

// Performs Right Rotation
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* t = x->right;

    x->right = y;
    y->left = t;

    updateHeight(y);
    updateHeight(x);

    return x;
}

// Performs Left Rotation
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* t = y->left;

    y->left = x;
    x->right = t;

    updateHeight(x);
    updateHeight(y);

    return y;
}

// Inserts a Key and Reports AVL Rotations
Node* insert(Node* root, int key, string &rotation, int &imbalance) {
    if (root == NULL)
        return new Node(key);

    if (key < root->data)
        root->left = insert(root->left, key, rotation, imbalance);

    else if (key > root->data)
        root->right = insert(root->right, key, rotation, imbalance);

    else
        return root;

    updateHeight(root);

    int bf = getBalance(root);

    if (bf > 1 && key < root->left->data) {
        rotation = "LL";
        imbalance = root->data;
        return rightRotate(root);
    }

    if (bf < -1 && key > root->right->data) {
        rotation = "RR";
        imbalance = root->data;
        return leftRotate(root);
    }

    if (bf > 1 && key > root->left->data) {
        rotation = "LR";
        imbalance = root->data;
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (bf < -1 && key < root->right->data) {
        rotation = "RL";
        imbalance = root->data;
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Prints Preorder with Balance Factors
void preorder(Node* root) {
    if (root == NULL) return;

    cout << root->data << "(" << getBalance(root) << ") ";

    preorder(root->left);
    preorder(root->right);
}

int main() {
    int n;
    cin >> n;

    Node* root = NULL;

    for (int i = 0; i < n; i++) {
        int key;
        cin >> key;

        string rotation = "No rotation";
        int imbalance = -1;

        root = insert(root, key, rotation, imbalance);

        cout << "Insert " << key << ": ";

        if (rotation == "No rotation")
            cout << "No rotation\n";
        else
            cout << rotation << " at " << imbalance << "\n";
    }

    cout << "Preorder: ";
    preorder(root);
    cout << endl;

    return 0;
}
