
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key;
    Node *left, *right;

    Node(int x) {
        key = x;
        left = right = NULL;
    }
};

// Merge two skew heaps
Node* merge(Node* a, Node* b) {
    if (a == NULL)
        return b;

    if (b == NULL)
        return a;

    // Keep the smaller root as the main root
    if (a->key > b->key)
        swap(a, b);

    // Merge the right subtree with the other heap
    a->right = merge(a->right, b);

    // Swap left and right children
    swap(a->left, a->right);

    return a;
}

// Insert a new element
Node* insert(Node* root, int x) {
    Node* node = new Node(x);
    return merge(root, node);
}

// Get minimum element
int getMin(Node* root) {
    if (root == NULL)
        return -1;

    return root->key;
}

// Delete minimum element
Node* deleteMin(Node* root) {
    if (root == NULL)
        return NULL;

    Node* leftHeap = root->left;
    Node* rightHeap = root->right;

    delete root;

    return merge(leftHeap, rightHeap);
}

// Build skew heap from an array
Node* buildHeap(vector<int>& a) {
    Node* root = NULL;

    for (int x : a)
        root = insert(root, x);

    return root;
}

// Level order traversal
void levelOrder(Node* root) {
    if (root == NULL) {
        cout << "Heap is empty\n";
        return;
    }

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();

        cout << curr->key << " ";

        if (curr->left)
            q.push(curr->left);

        if (curr->right)
            q.push(curr->right);
    }

    cout << "\n";
}

// Inorder traversal
void inorder(Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

int main() {
    int n;
    cin >> n;

    vector<int> a(n);

    for (int i = 0; i < n; i++)
        cin >> a[i];

    // Build skew heap
    Node* root = buildHeap(a);

    cout << "Skew Heap: ";
    levelOrder(root);

    // Find minimum
    cout << "Minimum: " << getMin(root) << "\n";

    // Insert a new element
    int x;
    cin >> x;

    root = insert(root, x);

    cout << "After insertion: ";
    levelOrder(root);

    // Delete minimum
    root = deleteMin(root);

    cout << "After deleting minimum: ";
    levelOrder(root);

    return 0;
}

/*
VIVA NOTES:

1. Skew Heap is a self-adjusting heap.

2. It follows the min-heap property:
   Parent key <= child keys.

3. Unlike a Leftist Heap, it does not store NPL
   (Null Path Length) or rank information.

4. Merge is the main operation of a skew heap.

5. During merge:
   - Select the smaller root.
   - Recursively merge its right subtree with
     the other heap.
   - Swap its left and right children.

6. Insert:
   Create a single-node heap and merge it
   with the existing heap.

7. Delete Minimum:
   Remove the root and merge its left and
   right subtrees.

8. Find Minimum: O(1)

9. Merge, Insert, Delete Minimum:
   O(log n) amortized.

10. Worst-case time for a single merge:
    O(n).

11. Skew Heap does not require explicit
    balancing information.
*/
