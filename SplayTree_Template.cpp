
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node *left, *right;

    Node(int x) {
        data = x;
        left = right = NULL;
    }
};

// Right rotation
Node* rightRotate(Node* x) {
    Node* y = x->left;
    x->left = y->right;
    y->right = x;
    return y;
}

// Left rotation
Node* leftRotate(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    return y;
}

// Move the required node to the root
Node* splay(Node* root, int key) {
    if (root == NULL || root->data == key)
        return root;

    // Key lies in the left subtree
    if (key < root->data) {
        if (root->left == NULL)
            return root;

        // Zig-Zig case (Left-Left)
        if (key < root->left->data) {
            root->left->left = splay(root->left->left, key);
            root = rightRotate(root);
        }

        // Zig-Zag case (Left-Right)
        else if (key > root->left->data) {
            root->left->right = splay(root->left->right, key);

            if (root->left->right != NULL)
                root->left = leftRotate(root->left);
        }

        if (root->left == NULL)
            return root;

        return rightRotate(root);
    }

    // Key lies in the right subtree
    else {
        if (root->right == NULL)
            return root;

        // Zag-Zag case (Right-Right)
        if (key > root->right->data) {
            root->right->right = splay(root->right->right, key);
            root = leftRotate(root);
        }

        // Zag-Zig case (Right-Left)
        else if (key < root->right->data) {
            root->right->left = splay(root->right->left, key);

            if (root->right->left != NULL)
                root->right = rightRotate(root->right);
        }

        if (root->right == NULL)
            return root;

        return leftRotate(root);
    }
}

// Insert a new key
Node* insert(Node* root, int key) {
    if (root == NULL)
        return new Node(key);

    root = splay(root, key);

    if (root->data == key)
        return root;

    Node* node = new Node(key);

    if (key < root->data) {
        node->right = root;
        node->left = root->left;
        root->left = NULL;
    } else {
        node->left = root;
        node->right = root->right;
        root->right = NULL;
    }

    return node;
}

// Search for a key
bool search(Node*& root, int key) {
    root = splay(root, key);

    return root != NULL && root->data == key;
}

// Delete a key
Node* deleteNode(Node* root, int key) {
    if (root == NULL)
        return NULL;

    root = splay(root, key);

    if (root->data != key)
        return root;

    Node* temp = root;

    if (root->left == NULL) {
        root = root->right;
    } else {
        Node* rightSubtree = root->right;

        root = splay(root->left, key);
        root->right = rightSubtree;
    }

    delete temp;
    return root;
}

// Inorder traversal
void inorder(Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Preorder traversal
void preorder(Node* root) {
    if (root == NULL)
        return;

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

// Level order traversal
void levelOrder(Node* root) {
    if (root == NULL)
        return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();

        cout << curr->data << " ";

        if (curr->left)
            q.push(curr->left);

        if (curr->right)
            q.push(curr->right);
    }
}

int main() {
    Node* root = NULL;

    int n;
    cin >> n;

    // Insert elements
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        root = insert(root, x);
    }

    cout << "Inorder: ";
    inorder(root);
    cout << "\n";

    cout << "Preorder: ";
    preorder(root);
    cout << "\n";

    cout << "Level Order: ";
    levelOrder(root);
    cout << "\n";

    // Search
    int x;
    cin >> x;

    if (search(root, x))
        cout << "Found. Root: " << root->data << "\n";
    else
        cout << "Not Found. Root: " << root->data << "\n";

    // Delete
    int k;
    cin >> k;

    root = deleteNode(root, k);

    cout << "After deletion: ";
    inorder(root);
    cout << "\n";

    return 0;
}

/*
VIVA NOTES:

1. Splay Tree is a self-adjusting Binary Search Tree.

2. Whenever a node is accessed, it is moved to the root
   using rotations. This operation is called splaying.

3. Four rotation cases:

   Zig-Zig  : Left-Left
   Zag-Zag  : Right-Right
   Zig-Zag  : Left-Right
   Zag-Zig  : Right-Left

4. Zig:
   Single rotation when the accessed node is a child of root.

5. Zig-Zig:
   Two rotations in the same direction.

6. Zig-Zag:
   Two rotations in opposite directions.

7. Search:
   Searches the key and splays the found node to root.
   If absent, the last accessed node is splayed.

8. Insert:
   Inserts a key and makes the new node the root.

9. Delete:
   Splays the key to root, removes it and joins
   its left and right subtrees.

10. Amortized time complexity:
    Search   : O(log n)
    Insert   : O(log n)
    Delete   : O(log n)

11. Worst-case time for a single operation: O(n).

12. No extra balance factor or color is stored.
*/
