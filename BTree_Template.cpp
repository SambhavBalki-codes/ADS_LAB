
#include <bits/stdc++.h>
using namespace std;

struct Node {
    vector<int> keys;
    vector<Node*> child;
    int n;
    bool leaf;

    Node(bool isLeaf) {
        n = 0;
        leaf = isLeaf;
    }
};

// Search a key in the B-Tree.
// Returns the node and index where the key is found.
// If not found, returns {NULL, -1}.
pair<Node*, int> search(Node* root, int k) {
    if (root == NULL) return {NULL, -1};

    int i = 0;

    while (i < root->n && k > root->keys[i])
        i++;

    if (i < root->n && root->keys[i] == k)
        return {root, i};

    if (root->leaf)
        return {NULL, -1};

    return search(root->child[i], k);
}

// Split a full child before inserting into it.
// Full node = node containing maximum 2*t-1 keys.
// Median key moves to the parent.
// Remaining keys are divided between two children.
void splitChild(Node* parent, int i, int t) {
    Node* y = parent->child[i];
    Node* z = new Node(y->leaf);

    z->n = t - 1;

    // Move the last t-1 keys to the new node.
    for (int j = 0; j < t - 1; j++)
        z->keys.push_back(y->keys[j + t]);

    // Move the last t children if the node is not a leaf.
    if (!y->leaf) {
        for (int j = 0; j < t; j++)
            z->child.push_back(y->child[j + t]);
    }

    int mid = y->keys[t - 1];

    y->keys.resize(t - 1);
    if (!y->leaf)
        y->child.resize(t);

    y->n = t - 1;

    parent->child.insert(parent->child.begin() + i + 1, z);
    parent->keys.insert(parent->keys.begin() + i, mid);

    parent->n++;
}

// Insert into a non-full node.
// Non-full node = node having fewer than 2*t-1 keys,
// so it has space for at least one more key.
void insertNonFull(Node* root, int k, int t) {
    int i = root->n - 1;

    if (root->leaf) {
        // Find the correct sorted position.
        while (i >= 0 && k < root->keys[i])
            i--;

        root->keys.insert(root->keys.begin() + i + 1, k);
        root->n++;
    }
    else {
        // Find the child where the key should go.
        while (i >= 0 && k < root->keys[i])
            i--;

        i++;

        // Proactive splitting:
        // Split a full child BEFORE going inside it.
        if (root->child[i]->n == 2 * t - 1) {
            splitChild(root, i, t);

            // Decide which side of the promoted key to enter.
            if (k > root->keys[i])
                i++;
            else if (k == root->keys[i])
                return;
        }

        insertNonFull(root->child[i], k, t);
    }
}

// Insert a key into the B-Tree.
// If the root is full, create a new root and split it.
void insert(Node*& root, int k, int t) {
    if (search(root, k).first != NULL)
        return;

    if (root == NULL) {
        root = new Node(true);
        root->keys.push_back(k);
        root->n = 1;
        return;
    }

    // Root is full when it contains 2*t-1 keys.
    if (root->n == 2 * t - 1) {
        Node* s = new Node(false);

        s->child.push_back(root);

        splitChild(s, 0, t);

        int i = 0;
        if (k > s->keys[0])
            i++;

        insertNonFull(s->child[i], k, t);
        root = s;
    }
    else {
        insertNonFull(root, k, t);
    }
}

// Find the first position where key >= k.
int findKey(Node* root, int k) {
    int i = 0;

    while (i < root->n && root->keys[i] < k)
        i++;

    return i;
}

// Delete a key from a leaf node.
void removeFromLeaf(Node* root, int idx) {
    root->keys.erase(root->keys.begin() + idx);
    root->n--;
}

// Find the predecessor of a key.
// Predecessor = largest key in the left subtree.
int getPred(Node* root, int idx) {
    Node* curr = root->child[idx];

    while (!curr->leaf)
        curr = curr->child[curr->n];

    return curr->keys[curr->n - 1];
}

// Find the successor of a key.
// Successor = smallest key in the right subtree.
int getSucc(Node* root, int idx) {
    Node* curr = root->child[idx + 1];

    while (!curr->leaf)
        curr = curr->child[0];

    return curr->keys[0];
}

// Borrow a key from the previous (left) sibling.
// The parent separator key moves into the child.
void borrowFromPrev(Node* root, int idx) {
    Node* child = root->child[idx];
    Node* sibling = root->child[idx - 1];

    child->keys.insert(child->keys.begin(), root->keys[idx - 1]);

    if (!child->leaf) {
        child->child.insert(child->child.begin(), sibling->child.back());
        sibling->child.pop_back();
    }

    root->keys[idx - 1] = sibling->keys.back();
    sibling->keys.pop_back();

    child->n++;
    sibling->n--;
}

// Borrow a key from the next (right) sibling.
void borrowFromNext(Node* root, int idx) {
    Node* child = root->child[idx];
    Node* sibling = root->child[idx + 1];

    child->keys.push_back(root->keys[idx]);

    if (!child->leaf) {
        child->child.push_back(sibling->child.front());
        sibling->child.erase(sibling->child.begin());
    }

    root->keys[idx] = sibling->keys.front();
    sibling->keys.erase(sibling->keys.begin());

    child->n++;
    sibling->n--;
}

// Merge child[idx], the parent separator key,
// and child[idx+1] into one node.
void merge(Node* root, int idx) {
    Node* child = root->child[idx];
    Node* sibling = root->child[idx + 1];

    child->keys.push_back(root->keys[idx]);

    for (int x : sibling->keys)
        child->keys.push_back(x);

    if (!child->leaf) {
        for (Node* x : sibling->child)
            child->child.push_back(x);
    }

    child->n += sibling->n + 1;

    root->keys.erase(root->keys.begin() + idx);
    root->child.erase(root->child.begin() + idx + 1);

    root->n--;

    delete sibling;
}

// Ensure that the child has at least t keys before descending.
// If it has only t-1 keys, borrow or merge.
void fill(Node* root, int idx, int t) {
    if (idx != 0 && root->child[idx - 1]->n >= t)
        borrowFromPrev(root, idx);

    else if (idx != root->n && root->child[idx + 1]->n >= t)
        borrowFromNext(root, idx);

    else {
        if (idx != root->n)
            merge(root, idx);
        else
            merge(root, idx - 1);
    }
}

// Delete a key from an internal (non-leaf) node.
void removeFromNonLeaf(Node* root, int idx, int t) {
    int k = root->keys[idx];

    // If left child has enough keys, replace with predecessor.
    if (root->child[idx]->n >= t) {
        int pred = getPred(root, idx);
        root->keys[idx] = pred;
        remove(root->child[idx], pred, t);
    }

    // Otherwise, use successor from the right child.
    else if (root->child[idx + 1]->n >= t) {
        int succ = getSucc(root, idx);
        root->keys[idx] = succ;
        remove(root->child[idx + 1], succ, t);
    }

    // If both children have minimum keys, merge them.
    else {
        merge(root, idx);
        remove(root->child[idx], k, t);
    }
}

// Main recursive deletion function.
void remove(Node* root, int k, int t) {
    if (root == NULL)
        return;

    int idx = findKey(root, k);

    // Key is present in this node.
    if (idx < root->n && root->keys[idx] == k) {
        if (root->leaf)
            removeFromLeaf(root, idx);
        else
            removeFromNonLeaf(root, idx, t);
    }
    else {
        // Key is not present and this is a leaf.
        if (root->leaf)
            return;

        bool flag = (idx == root->n);

        // Ensure child has enough keys before descending.
        if (root->child[idx]->n < t)
            fill(root, idx, t);

        if (flag && idx > root->n)
            remove(root->child[idx - 1], k, t);
        else
            remove(root->child[idx], k, t);
    }
}

// Public deletion function.
// If root becomes empty, make its only child the new root.
void deleteKey(Node*& root, int k, int t) {
    if (root == NULL)
        return;

    if (search(root, k).first == NULL)
        return;

    remove(root, k, t);

    if (root->n == 0) {
        Node* temp = root;

        if (root->leaf)
            root = NULL;
        else
            root = root->child[0];

        delete temp;
    }
}

// Print all nodes level by level.
void levelOrder(Node* root) {
    if (root == NULL)
        return;

    queue<Node*> q;
    q.push(root);

    int level = 0;

    while (!q.empty()) {
        int sz = q.size();

        cout << "Level " << level << ": ";

        while (sz--) {
            Node* curr = q.front();
            q.pop();

            cout << "[";

            for (int i = 0; i < curr->n; i++) {
                cout << curr->keys[i];

                if (i != curr->n - 1)
                    cout << " ";
            }

            cout << "] ";

            if (!curr->leaf) {
                for (Node* x : curr->child)
                    q.push(x);
            }
        }

        cout << "\n";
        level++;
    }
}

int main() {
    int t, n;
    cin >> t >> n;

    Node* root = NULL;

    // Insert n keys into the B-Tree.
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        insert(root, x, t);
    }

    cout << "B-Tree:\n";
    levelOrder(root);

    // Search queries.
    int q;
    cin >> q;

    while (q--) {
        int k;
        cin >> k;

        pair<Node*, int> ans = search(root, k);

        if (ans.first != NULL)
            cout << "Search " << k << ": Found in node at index "
                 << ans.second << "\n";
        else
            cout << "Search " << k << ": Not Found\n";
    }

    // Deletion queries.
    int d;
    cin >> d;

    while (d--) {
        int k;
        cin >> k;

        if (search(root, k).first == NULL) {
            cout << "Delete " << k << ": Not Found\n";
        }
        else {
            deleteKey(root, k, t);
            cout << "After deleting " << k << ":\n";
            levelOrder(root);
        }
    }

    return 0;
}

/*
IMPORTANT B-TREE TERMS:

1. Minimum degree (t):
   Controls the minimum and maximum number of keys in a node.

2. Maximum keys:
   2*t - 1 keys per node.

3. Minimum keys:
   t - 1 keys per non-root node.

4. Full node:
   A node containing exactly 2*t - 1 keys.
   It cannot accept another key directly.

5. Non-full node:
   A node containing fewer than 2*t - 1 keys.
   It has space for another key.

6. Proactive splitting:
   Splitting a full child BEFORE inserting into it.
   This ensures we always insert into a non-full node.

7. splitChild():
   Splits a full node and moves its median key to the parent.

8. insertNonFull():
   Inserts a key into a node that is not full.

9. Deletion:
   - Leaf node: Directly remove the key.
   - Internal node: Replace using predecessor or successor.
   - Borrow: Take a key from a sibling through the parent.
   - Merge: Combine two children with their parent separator key.

10. Root adjustment:
    If the root becomes empty after deletion, its only child
    becomes the new root.

TIME COMPLEXITY:
- Search: O(log n)
- Insertion: O(log n)
- Deletion: O(log n)
*/
