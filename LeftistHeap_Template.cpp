
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key, npl;
    Node* left;
    Node* right;

    Node(int x) {
        key = x;
        npl = 0;
        left = right = NULL;
    }
};

// Build binary tree from level-order array (-1 means NULL)
Node* buildTree(vector<int>& a) {
    if(a.empty() || a[0] == -1)
        return NULL;

    Node* root = new Node(a[0]);
    queue<Node*> q;
    q.push(root);

    int i = 1;

    while(!q.empty() && i < a.size()) {
        Node* curr = q.front();
        q.pop();

        if(a[i] != -1) {
            curr->left = new Node(a[i]);
            q.push(curr->left);
        }
        i++;

        if(i < a.size()) {
            if(a[i] != -1) {
                curr->right = new Node(a[i]);
                q.push(curr->right);
            }
            i++;
        }
    }

    return root;
}

// Calculate NPL and check leftist property
int calculateNPL(Node* root, bool& valid, int& violated) {
    if(root == NULL)
        return -1;

    int l = calculateNPL(root->left, valid, violated);
    int r = calculateNPL(root->right, valid, violated);

    root->npl = 1 + min(l, r);

    if(l < r && valid) {
        valid = false;
        violated = root->key;
    }

    return root->npl;
}

// Print level-order traversal with NPL
void levelOrder(Node* root) {
    if(root == NULL)
        return;

    queue<Node*> q;
    q.push(root);

    while(!q.empty()) {
        Node* curr = q.front();
        q.pop();

        cout << curr->key << "(" << curr->npl << ") ";

        if(curr->left)
            q.push(curr->left);

        if(curr->right)
            q.push(curr->right);
    }

    cout << "\n";
}

int main() {
    int n;
    cin >> n;

    vector<int> a(n);

    for(int i = 0; i < n; i++)
        cin >> a[i];

    Node* root = buildTree(a);

    bool valid = true;
    int violated = -1;

    calculateNPL(root, valid, violated);

    levelOrder(root);

    if(valid)
        cout << "Leftist property: YES\n";
    else
        cout << "Leftist property: NO (violated at "
             << violated << ")\n";

    return 0;
}

/*
LEFTIST HEAP:

1. NPL (Null Path Length):
   - NPL(NULL) = -1.
   - NPL(leaf) = 0.
   - NPL(node) = 1 + min(NPL(left), NPL(right)).

2. LEFTIST PROPERTY:
   - NPL(left) >= NPL(right) at every node.

3. If any node violates this condition,
   the tree is not a leftist heap.

4. This program checks only the leftist property,
   NOT the heap-order property.

5. NPL calculation: O(n).
   Level-order traversal: O(n).
*/
