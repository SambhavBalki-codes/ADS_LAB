
#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long sum;
    int mn, mx;
    int minIndex, maxIndex;
    int minCount;
};

Node mergeNode(Node a, Node b) {
    Node ans;

    // Range sum
    ans.sum = a.sum + b.sum;

    // Range minimum and its index
    if (a.mn < b.mn) {
        ans.mn = a.mn;
        ans.minIndex = a.minIndex;
        ans.minCount = a.minCount;
    }
    else if (b.mn < a.mn) {
        ans.mn = b.mn;
        ans.minIndex = b.minIndex;
        ans.minCount = b.minCount;
    }
    else {
        ans.mn = a.mn;
        ans.minIndex = min(a.minIndex, b.minIndex);
        ans.minCount = a.minCount + b.minCount;
    }

    // Range maximum and its index
    if (a.mx > b.mx) {
        ans.mx = a.mx;
        ans.maxIndex = a.maxIndex;
    }
    else if (b.mx > a.mx) {
        ans.mx = b.mx;
        ans.maxIndex = b.maxIndex;
    }
    else {
        ans.mx = a.mx;
        ans.maxIndex = min(a.maxIndex, b.maxIndex);
    }

    return ans;
}

// BUILD TREE
void buildTree(vector<Node>& tree, vector<int>& a,
               int i, int l, int r) {
    if (l == r) {
        tree[i] = {a[l], a[l], a[l], l, l, 1};
        return;
    }

    int mid = (l + r) / 2;

    buildTree(tree, a, 2 * i, l, mid);
    buildTree(tree, a, 2 * i + 1, mid + 1, r);

    tree[i] = mergeNode(tree[2 * i], tree[2 * i + 1]);
}

// APPLY LAZY UPDATE
// Adds x to every element in this node's range.
void apply(vector<Node>& tree, vector<long long>& lazy,
           int i, int l, int r, long long x) {
    tree[i].sum += (r - l + 1) * x;
    tree[i].mn += x;
    tree[i].mx += x;

    lazy[i] += x;
}

// PUSH LAZY UPDATE TO CHILDREN
void push(vector<Node>& tree, vector<long long>& lazy,
          int i, int l, int r) {
    if (lazy[i] == 0 || l == r)
        return;

    int mid = (l + r) / 2;

    apply(tree, lazy, 2 * i, l, mid, lazy[i]);
    apply(tree, lazy, 2 * i + 1, mid + 1, r, lazy[i]);

    lazy[i] = 0;
}

// POINT UPDATE
// Set a[index] = x.
void pointUpdate(vector<Node>& tree, vector<long long>& lazy,
                 int i, int l, int r, int index, int x) {
    if (l == r) {
        tree[i] = {x, x, x, l, l, 1};
        lazy[i] = 0;
        return;
    }

    push(tree, lazy, i, l, r);

    int mid = (l + r) / 2;

    if (index <= mid)
        pointUpdate(tree, lazy, 2 * i, l, mid, index, x);
    else
        pointUpdate(tree, lazy, 2 * i + 1, mid + 1, r, index, x);

    tree[i] = mergeNode(tree[2 * i], tree[2 * i + 1]);
}

// RANGE UPDATE
// Add x to every element in [ql, qr].
// Uses lazy propagation.
void rangeUpdate(vector<Node>& tree, vector<long long>& lazy,
                 int i, int l, int r, int ql, int qr, long long x) {
    if (r < ql || l > qr)
        return;

    if (ql <= l && r <= qr) {
        apply(tree, lazy, i, l, r, x);
        return;
    }

    push(tree, lazy, i, l, r);

    int mid = (l + r) / 2;

    rangeUpdate(tree, lazy, 2 * i, l, mid, ql, qr, x);
    rangeUpdate(tree, lazy, 2 * i + 1, mid + 1, r, ql, qr, x);

    tree[i] = mergeNode(tree[2 * i], tree[2 * i + 1]);
}

// RANGE QUERY
// Returns sum, minimum, maximum, their indices and min frequency.
Node rangeQuery(vector<Node>& tree, vector<long long>& lazy,
                int i, int l, int r, int ql, int qr) {
    // No overlap
    if (r < ql || l > qr) {
        return {0, INT_MAX, INT_MIN, INT_MAX, INT_MAX, 0};
    }

    // Complete overlap
    if (ql <= l && r <= qr)
        return tree[i];

    // Partial overlap
    push(tree, lazy, i, l, r);

    int mid = (l + r) / 2;

    Node left = rangeQuery(tree, lazy, 2 * i, l, mid, ql, qr);
    Node right = rangeQuery(tree, lazy, 2 * i + 1, mid + 1, r, ql, qr);

    return mergeNode(left, right);
}

// RANGE SUM QUERY
long long rangeSum(vector<Node>& tree, vector<long long>& lazy,
                   int n, int l, int r) {
    return rangeQuery(tree, lazy, 1, 0, n - 1, l, r).sum;
}

// RANGE MINIMUM QUERY
int rangeMin(vector<Node>& tree, vector<long long>& lazy,
             int n, int l, int r) {
    return rangeQuery(tree, lazy, 1, 0, n - 1, l, r).mn;
}

// RANGE MAXIMUM QUERY
int rangeMax(vector<Node>& tree, vector<long long>& lazy,
             int n, int l, int r) {
    return rangeQuery(tree, lazy, 1, 0, n - 1, l, r).mx;
}

// RANGE MINIMUM INDEX QUERY
// If multiple minimum values exist, returns the first index.
int rangeMinIndex(vector<Node>& tree, vector<long long>& lazy,
                  int n, int l, int r) {
    return rangeQuery(tree, lazy, 1, 0, n - 1, l, r).minIndex;
}

// RANGE MAXIMUM INDEX QUERY
// If multiple maximum values exist, returns the first index.
int rangeMaxIndex(vector<Node>& tree, vector<long long>& lazy,
                  int n, int l, int r) {
    return rangeQuery(tree, lazy, 1, 0, n - 1, l, r).maxIndex;
}

// RANGE MINIMUM WITH FREQUENCY
int rangeMinCount(vector<Node>& tree, vector<long long>& lazy,
                  int n, int l, int r) {
    return rangeQuery(tree, lazy, 1, 0, n - 1, l, r).minCount;
}

int main() {
    int n;
    cin >> n;

    vector<int> a(n);

    for (int i = 0; i < n; i++)
        cin >> a[i];

    vector<Node> tree(4 * n);
    vector<long long> lazy(4 * n, 0);

    buildTree(tree, a, 1, 0, n - 1);

    // Example queries
    int l, r;
    cin >> l >> r;

    if (l < 0 || r >= n || l > r) {
        cout << "Invalid query\n";
        return 0;
    }

    cout << "Sum = " << rangeSum(tree, lazy, n, l, r) << "\n";
    cout << "Minimum = " << rangeMin(tree, lazy, n, l, r) << "\n";
    cout << "Maximum = " << rangeMax(tree, lazy, n, l, r) << "\n";
    cout << "Minimum Index = " << rangeMinIndex(tree, lazy, n, l, r) << "\n";
    cout << "Maximum Index = " << rangeMaxIndex(tree, lazy, n, l, r) << "\n";
    cout << "Minimum Frequency = " << rangeMinCount(tree, lazy, n, l, r) << "\n";

    return 0;
}

/*
IMPORTANT SEGMENT TREE CONCEPTS:

1. Build Tree:
   Creates the segment tree from the given array.

2. Point Update:
   Changes one element.
   Example: a[2] = 10.

3. Range Update:
   Adds a value to every element in a range.
   Example: add 5 to indices [1, 4].

4. Lazy Propagation:
   Delays updating child nodes until they are needed.
   This avoids visiting every element during range updates.

5. Range Sum:
   Returns the sum of elements in [l, r].

6. Range Minimum:
   Returns the smallest element in [l, r].

7. Range Maximum:
   Returns the largest element in [l, r].

8. Range Minimum Index:
   Returns the index of the first occurrence of the minimum.

9. Range Maximum Index:
   Returns the index of the first occurrence of the maximum.

10. Range Minimum Frequency:
    Returns how many times the minimum occurs in the range.

TIME COMPLEXITY:
- Build Tree: O(n)
- Point Update: O(log n)
- Range Update: O(log n)
- Range Sum: O(log n)
- Range Minimum: O(log n)
- Range Maximum: O(log n)
- Minimum/Maximum Index: O(log n)
- Minimum Frequency: O(log n)

SPACE COMPLEXITY: O(n)
*/
