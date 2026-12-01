
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key, degree;
    bool mark;
    Node *parent, *child, *left, *right;

    Node(int x) {
        key = x;
        degree = 0;
        mark = false;
        parent = child = NULL;
        left = right = this;
    }
};

struct FibonacciHeap {
    Node* minNode;
    int n;

    FibonacciHeap() {
        minNode = NULL;
        n = 0;
    }

    // Insert a node into the root list
    Node* insert(int x) {
        Node* node = new Node(x);

        if (minNode == NULL) {
            minNode = node;
        } else {
            node->left = minNode;
            node->right = minNode->right;
            minNode->right->left = node;
            minNode->right = node;

            if (node->key < minNode->key)
                minNode = node;
        }

        n++;
        return node;
    }

    // Find minimum element
    int getMin() {
        if (minNode == NULL)
            return -1;

        return minNode->key;
    }

    // Add a node to the root list
    void addRoot(Node* x) {
        x->parent = NULL;
        x->mark = false;

        if (minNode == NULL) {
            x->left = x->right = x;
            minNode = x;
        } else {
            x->left = minNode;
            x->right = minNode->right;
            minNode->right->left = x;
            minNode->right = x;

            if (x->key < minNode->key)
                minNode = x;
        }
    }

    // Remove a node from its circular doubly linked list
    void removeNode(Node* x) {
        x->left->right = x->right;
        x->right->left = x->left;
        x->left = x->right = x;
    }

    // Make y a child of x
    void link(Node* y, Node* x) {
        removeNode(y);
        y->parent = x;
        y->mark = false;

        if (x->child == NULL) {
            x->child = y;
            y->left = y->right = y;
        } else {
            y->left = x->child;
            y->right = x->child->right;
            x->child->right->left = y;
            x->child->right = y;
        }

        x->degree++;
    }

    // Combine roots having the same degree
    void consolidate() {
        if (minNode == NULL)
            return;

        vector<Node*> roots;
        Node* curr = minNode;

        do {
            roots.push_back(curr);
            curr = curr->right;
        } while (curr != minNode);

        int size = 2 * (int)log2(max(1, n)) + 5;
        vector<Node*> a(size, NULL);

        for (Node* w : roots) {
            Node* x = w;
            int d = x->degree;

            while (a[d] != NULL) {
                Node* y = a[d];

                if (x->key > y->key)
                    swap(x, y);

                link(y, x);
                a[d] = NULL;
                d++;
            }

            a[d] = x;
        }

        minNode = NULL;

        for (Node* x : a) {
            if (x != NULL) {
                x->left = x->right = x;
                addRoot(x);
            }
        }
    }

    // Extract minimum node
    int extractMin() {
        if (minNode == NULL)
            return -1;

        Node* z = minNode;
        int ans = z->key;

        if (z->child != NULL) {
            vector<Node*> children;
            Node* x = z->child;

            do {
                children.push_back(x);
                x = x->right;
            } while (x != z->child);

            for (Node* x : children) {
                removeNode(x);
                addRoot(x);
            }
        }

        Node* next = z->right;
        removeNode(z);

        if (next == z) {
            minNode = NULL;
        } else {
            minNode = next;
            consolidate();
        }

        delete z;
        n--;

        return ans;
    }

    // Find a node having the given key
    Node* findNode(Node* root, int x) {
        if (root == NULL)
            return NULL;

        Node* curr = root;

        do {
            if (curr->key == x)
                return curr;

            Node* found = findNode(curr->child, x);

            if (found != NULL)
                return found;

            curr = curr->right;
        } while (curr != root);

        return NULL;
    }

    // Cut a node from its parent
    void cut(Node* x, Node* y) {
        if (x->right == x) {
            y->child = NULL;
        } else {
            if (y->child == x)
                y->child = x->right;

            removeNode(x);
        }

        y->degree--;
        addRoot(x);
    }

    // Cascading cut operation
    void cascadingCut(Node* y) {
        Node* z = y->parent;

        if (z != NULL) {
            if (!y->mark) {
                y->mark = true;
            } else {
                cut(y, z);
                cascadingCut(z);
            }
        }
    }

    // Decrease the key of a node
    bool decreaseKey(int oldKey, int newKey) {
        if (newKey > oldKey)
            return false;

        Node* x = findNode(minNode, oldKey);

        if (x == NULL)
            return false;

        x->key = newKey;
        Node* y = x->parent;

        if (y != NULL && x->key < y->key) {
            cut(x, y);
            cascadingCut(y);
        }

        if (x->key < minNode->key)
            minNode = x;

        return true;
    }

    // Delete a node by decreasing it to a very small value
    bool deleteKey(int x) {
        Node* node = findNode(minNode, x);

        if (node == NULL)
            return false;

        // Decrease to a value smaller than all current keys
        int newKey = INT_MIN;

        if (!decreaseKey(x, newKey))
            return false;

        extractMin();
        return true;
    }

    // Display all nodes recursively
    void displayTree(Node* root, int level) {
        if (root == NULL)
            return;

        Node* curr = root;

        do {
            for (int i = 0; i < level; i++)
                cout << "  ";

            cout << curr->key << " (degree " << curr->degree << ")\n";

            displayTree(curr->child, level + 1);
            curr = curr->right;

        } while (curr != root);
    }

    void display() {
        if (minNode == NULL) {
            cout << "Heap is empty\n";
            return;
        }

        cout << "Minimum: " << minNode->key << "\n";
        cout << "Fibonacci Heap:\n";
        displayTree(minNode, 0);
    }

    // Meld another heap into this heap
    void merge(FibonacciHeap& h) {
        if (h.minNode == NULL)
            return;

        if (minNode == NULL) {
            minNode = h.minNode;
            n = h.n;
        } else {
            Node* a = minNode->right;
            Node* b = h.minNode->left;

            minNode->right = h.minNode;
            h.minNode->left = minNode;
            a->left = b;
            b->right = a;

            if (h.minNode->key < minNode->key)
                minNode = h.minNode;

            n += h.n;
        }

        h.minNode = NULL;
        h.n = 0;
    }
};

int main() {
    FibonacciHeap h;

    int n;
    cin >> n;

    // Insert elements
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        h.insert(x);
    }

    h.display();

    cout << "Minimum: " << h.getMin() << "\n";

    // Extract minimum
    cout << "Extracted minimum: " << h.extractMin() << "\n";
    h.display();

    // Decrease key
    int oldKey, newKey;
    cin >> oldKey >> newKey;

    if (h.decreaseKey(oldKey, newKey))
        cout << "Key decreased successfully\n";
    else
        cout << "Invalid decrease key operation\n";

    h.display();

    // Delete key
    int x;
    cin >> x;

    if (h.deleteKey(x))
        cout << "Key deleted successfully\n";
    else
        cout << "Key not found\n";

    h.display();

    return 0;
}

/*
VIVA NOTES:

1. Fibonacci Heap is a collection of min-heap-ordered trees.

2. Root nodes are maintained in a circular doubly linked list.

3. Each node stores:
   key, degree, mark, parent, child, left and right.

4. Degree = Number of children of a node.

5. Mark = Indicates whether a node has lost a child
   since it became a child of another node.

6. Insert:
   Adds a node to the root list.
   Amortized O(1).

7. Find Minimum:
   Minimum pointer directly gives the smallest key.
   O(1).

8. Extract Minimum:
   Removes minimum, moves its children to root list,
   and consolidates trees.
   Amortized O(log n).

9. Consolidation:
   Combines trees having the same degree.

10. Decrease Key:
    Reduces a node's key and performs cuts if heap order
    is violated.
    Amortized O(1).

11. Cascading Cut:
    Repeatedly cuts marked parent nodes when required.

12. Merge:
    Joins two root lists.
    O(1).

13. Delete:
    Decrease key followed by extract minimum.
    Amortized O(log n).
*/
