
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* child;
    Node* sibling;

    Node(int x) {
        data = x;
        child = NULL;
        sibling = NULL;
    }
};

// Link two binomial trees of the same order.
// The root of the second tree becomes the leftmost child
// of the root of the first tree.
Node* linkTrees(Node* a, Node* b) {
    b->sibling = a->child;
    a->child = b;
    return a;
}

// Build binomial tree B_k recursively.
// B_0 contains only one node.
// B_k is made by linking two copies of B_(k-1).
Node* buildTree(int k, int& value) {
    Node* root = new Node(value++);

    if (k == 0)
        return root;

    Node* a = buildTree(k - 1, value);
    Node* b = buildTree(k - 1, value);

    return linkTrees(a, b);
}

// Calculate the number of nodes at each depth.
void countDepth(Node* root, int depth, vector<int>& count) {
    if (root == NULL)
        return;

    count[depth]++;

    countDepth(root->child, depth + 1, count);
    countDepth(root->sibling, depth, count);
}

// Calculate binomial coefficient C(n,r).
long long combination(int n, int r) {
    if (r > n - r)
        r = n - r;

    long long ans = 1;

    for (int i = 0; i < r; i++) {
        ans = ans * (n - i) / (i + 1);
    }

    return ans;
}

int main() {
    int k;
    cin >> k;

    int value = 1;

    Node* root = buildTree(k, value);

    vector<int> count(k + 1, 0);

    countDepth(root, 0, count);

    int total = 0;

    for (int d = 0; d <= k; d++) {
        long long expected = combination(k, d);

        cout << "Depth " << d << ": " << count[d]
             << " nodes, C(" << k << "," << d << ") = "
             << expected;

        if (count[d] == expected)
            cout << " OK\n";
        else
            cout << " NOT OK\n";

        total += count[d];
    }

    cout << "Total nodes: " << total << "\n";

    return 0;
}

/*
IMPORTANT BINOMIAL TREE CONCEPTS:

1. B_0:
   A single node.

2. B_k:
   Formed by linking two copies of B_(k-1).

3. Linking:
   The root of one tree becomes the leftmost child
   of the other tree.

4. Node representation:
   child = pointer to leftmost child.
   sibling = pointer to next sibling.

5. Number of nodes:
   B_k contains exactly 2^k nodes.

6. Nodes at depth d:
   Exactly C(k,d) = k! / (d! * (k-d)!).

7. Height:
   Maximum depth is k.

8. Complexity:
   Building the tree: O(2^k).
   Counting nodes at all depths: O(2^k).
*/
