
#include <bits/stdc++.h>
using namespace std;

const int M = 4; // Maximum number of children in an internal node
const int MAX = M - 1; // Maximum keys in a node

struct Node {
    int key[MAX + 1];
    Node* child[M + 1];
    Node* next;
    int n;
    bool leaf;

    Node(bool isLeaf) {
        n = 0;
        leaf = isLeaf;
        next = NULL;

        for (int i = 0; i <= M; i++)
            child[i] = NULL;
    }
};

// Find the leaf node where a key should be present
Node* findLeaf(Node* root, int k) {
    if (root == NULL)
        return NULL;

    Node* curr = root;

    while (!curr->leaf) {
        int i = 0;

        while (i < curr->n && k >= curr->key[i])
            i++;

        curr = curr->child[i];
    }

    return curr;
}

// Search for a key
bool search(Node* root, int k) {
    Node* curr = findLeaf(root, k);

    if (curr == NULL)
        return false;

    for (int i = 0; i < curr->n; i++) {
        if (curr->key[i] == k)
            return true;
    }

    return false;
}

// Insert a key into a leaf node
void insertLeaf(Node* root, int k) {
    int i = root->n - 1;

    while (i >= 0 && root->key[i] > k) {
        root->key[i + 1] = root->key[i];
        i--;
    }

    root->key[i + 1] = k;
    root->n++;
}

// Recursive insertion
// Returns the separator key and new right node after a split
pair<int, Node*> insertRecursive(Node* root, int k) {
    if (root->leaf) {
        insertLeaf(root, k);

        if (root->n <= MAX)
            return {INT_MIN, NULL};

        Node* right = new Node(true);
        int mid = (root->n + 1) / 2;

        right->n = root->n - mid;

        for (int i = 0; i < right->n; i++)
            right->key[i] = root->key[mid + i];

        root->n = mid;

        right->next = root->next;
        root->next = right;

        return {right->key[0], right};
    }

    int i = 0;

    while (i < root->n && k >= root->key[i])
        i++;

    pair<int, Node*> result = insertRecursive(root->child[i], k);

    if (result.second == NULL)
        return {INT_MIN, NULL};

    int newKey = result.first;
    Node* newChild = result.second;

    for (int j = root->n; j > i; j--)
        root->key[j] = root->key[j - 1];

    for (int j = root->n + 1; j > i + 1; j--)
        root->child[j] = root->child[j - 1];

    root->key[i] = newKey;
    root->child[i + 1] = newChild;
    root->n++;

    if (root->n <= MAX)
        return {INT_MIN, NULL};

    Node* right = new Node(false);
    int mid = root->n / 2;

    int upKey = root->key[mid];

    right->n = root->n - mid - 1;

    for (int j = 0; j < right->n; j++)
        right->key[j] = root->key[mid + 1 + j];

    for (int j = 0; j <= right->n; j++)
        right->child[j] = root->child[mid + 1 + j];

    root->n = mid;

    return {upKey, right};
}

// Insert a key into the B+ tree
void insert(Node*& root, int k) {
    if (search(root, k))
        return;

    if (root == NULL) {
        root = new Node(true);
        root->key[0] = k;
        root->n = 1;
        return;
    }

    pair<int, Node*> result = insertRecursive(root, k);

    if (result.second != NULL) {
        Node* newRoot = new Node(false);

        newRoot->key[0] = result.first;
        newRoot->child[0] = root;
        newRoot->child[1] = result.second;
        newRoot->n = 1;

        root = newRoot;
    }
}

// Print all keys in sorted order using linked leaves
void displaySorted(Node* root) {
    if (root == NULL)
        return;

    Node* curr = root;

    while (!curr->leaf)
        curr = curr->child[0];

    while (curr != NULL) {
        for (int i = 0; i < curr->n; i++)
            cout << curr->key[i] << " ";

        curr = curr->next;
    }

    cout << "\n";
}

// Print the tree level-wise
void levelOrder(Node* root) {
    if (root == NULL)
        return;

    queue<Node*> q;
    q.push(root);

    int level = 0;

    while (!q.empty()) {
        int sz = q.size();

        cout << "Level " << level++ << ": ";

        while (sz--) {
            Node* curr = q.front();
            q.pop();

            cout << "[";

            for (int i = 0; i < curr->n; i++) {
                if (i > 0) cout << " ";
                cout << curr->key[i];
            }

            cout << "] ";

            if (!curr->leaf) {
                for (int i = 0; i <= curr->n; i++)
                    q.push(curr->child[i]);
            }
        }

        cout << "\n";
    }
}

int main() {
    Node* root = NULL;

    int n;
    cin >> n;

    // Insert n keys
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        insert(root, x);
    }

    cout << "B+ Tree:\n";
    levelOrder(root);

    cout << "Sorted keys: ";
    displaySorted(root);

    int q;
    cin >> q;

    // Search q keys
    while (q--) {
        int x;
        cin >> x;

        if (search(root, x))
            cout << x << ": Found\n";
        else
            cout << x << ": Not Found\n";
    }

    return 0;
}

/*
VIVA NOTES:

1. B+ Tree is a balanced multiway search tree.

2. All actual data keys are stored in leaf nodes.
   Internal nodes store separator keys for navigation.

3. All leaf nodes are at the same level.

4. Leaf nodes are connected using next pointers.
   This makes sequential and range queries efficient.

5. M is the maximum number of children in an internal node.
   MAX = M - 1 is the maximum number of keys.

6. Splitting:
   When a node exceeds its maximum number of keys,
   it is divided into two nodes.

7. Leaf split:
   The first key of the new right leaf is copied
   to the parent as a separator.

8. Internal split:
   The middle key moves up to the parent.

9. Duplicate keys are ignored.

10. Search, insertion: O(log n) for a balanced B+ tree.
    Range traversal: O(log n + k), where k is the
    number of reported keys.

11. This template implements insertion and search.
    Deletion with borrowing and merging is not included.
*/
