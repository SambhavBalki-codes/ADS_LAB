
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node *left, *right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};

// Builds Binary Tree using Level Order
Node* buildTree(vector<int> a) {
    if (a.size() == 0 || a[0] == -1)
        return NULL;

    Node* root = new Node(a[0]);
    queue<Node*> q;
    q.push(root);

    int i = 1;

    while (!q.empty() && i < a.size()) {
        Node* curr = q.front();
        q.pop();

        if (a[i] != -1) {
            curr->left = new Node(a[i]);
            q.push(curr->left);
        }
        i++;

        if (i < a.size() && a[i] != -1) {
            curr->right = new Node(a[i]);
            q.push(curr->right);
        }
        i++;
    }

    return root;
}

// Inorder Traversal
void inorder(Node* root) {
    if (root == NULL) return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Preorder Traversal
void preorder(Node* root) {
    if (root == NULL) return;

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

// Postorder Traversal
void postorder(Node* root) {
    if (root == NULL) return;

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

// Level Order Traversal
void levelOrder(Node* root) {
    if (root == NULL) return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();

        cout << curr->data << " ";

        if (curr->left != NULL)
            q.push(curr->left);

        if (curr->right != NULL)
            q.push(curr->right);
    }
}

// Searches for a Key
bool search(Node* root, int key) {
    if (root == NULL) return false;

    if (root->data == key) return true;

    return search(root->left, key) ||
           search(root->right, key);
}

// Calculates Height in Number of Nodes
int height(Node* root) {
    if (root == NULL) return 0;

    return 1 + max(height(root->left),
                   height(root->right));
}

// Counts Total Nodes
int countNodes(Node* root) {
    if (root == NULL) return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}

// Counts Leaf Nodes
int countLeafNodes(Node* root) {
    if (root == NULL) return 0;

    if (root->left == NULL && root->right == NULL)
        return 1;

    return countLeafNodes(root->left) +
           countLeafNodes(root->right);
}

// Finds Lowest Common Ancestor
Node* LCA(Node* root, int a, int b) {
    if (root == NULL) return NULL;

    if (root->data == a || root->data == b)
        return root;

    Node* left = LCA(root->left, a, b);
    Node* right = LCA(root->right, a, b);

    if (left != NULL && right != NULL)
        return root;

    if (left != NULL) return left;

    return right;
}

// Calculates Diameter in Number of Edges
int diameter(Node* root, int &ans) {
    if (root == NULL) return 0;

    int lh = diameter(root->left, ans);
    int rh = diameter(root->right, ans);

    ans = max(ans, lh + rh);

    return 1 + max(lh, rh);
}

int main() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];

    Node* root = buildTree(a);

    int q;
    cin >> q;

    while (q--) {
        int a, b;
        cin >> a >> b;

        if (!search(root, a) || !search(root, b)) {
            cout << "LCA(" << a << ", " << b
                 << ") = Key not found\n";
        }
        else {
            Node* ans = LCA(root, a, b);

            cout << "LCA(" << a << ", " << b
                 << ") = " << ans->data << "\n";
        }
    }

    int ans = 0;
    diameter(root, ans);

    cout << "Diameter: " << ans << endl;

    return 0;
}
