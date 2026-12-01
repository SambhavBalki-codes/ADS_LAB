
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int x, y;
    Node *NE, *NW, *SE, *SW;

    Node(int a, int b) {
        x = a;
        y = b;
        NE = NW = SE = SW = NULL;
    }
};

// Insert a point into the quadtree
Node* insert(Node* root, int x, int y) {
    if (root == NULL)
        return new Node(x, y);

    if (root->x == x && root->y == y)
        return root;

    // x >= root->x and y >= root->y -> NE
    if (x >= root->x && y >= root->y)
        root->NE = insert(root->NE, x, y);

    // x < root->x and y >= root->y -> NW
    else if (x < root->x && y >= root->y)
        root->NW = insert(root->NW, x, y);

    // x < root->x and y < root->y -> SW
    else if (x < root->x && y < root->y)
        root->SW = insert(root->SW, x, y);

    // x >= root->x and y < root->y -> SE
    else
        root->SE = insert(root->SE, x, y);

    return root;
}

// Search for a point and print its path
bool search(Node* root, int x, int y, string path = "Root") {
    if (root == NULL)
        return false;

    if (root->x == x && root->y == y) {
        cout << path;
        return true;
    }

    if (x >= root->x && y >= root->y)
        return search(root->NE, x, y, path + " -> NE");

    else if (x < root->x && y >= root->y)
        return search(root->NW, x, y, path + " -> NW");

    else if (x < root->x && y < root->y)
        return search(root->SW, x, y, path + " -> SW");

    else
        return search(root->SE, x, y, path + " -> SE");
}

// Print all points in the quadtree
void display(Node* root) {
    if (root == NULL)
        return;

    cout << "(" << root->x << "," << root->y << ") ";

    display(root->NE);
    display(root->NW);
    display(root->SE);
    display(root->SW);
}

int main() {
    Node* root = NULL;

    int n;
    cin >> n;

    // Insert n points
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        root = insert(root, x, y);
    }

    cout << "Quadtree: ";
    display(root);
    cout << "\n";

    int q;
    cin >> q;

    // Search q points
    while (q--) {
        int x, y;
        cin >> x >> y;

        cout << "(" << x << "," << y << "): ";

        if (search(root, x, y))
            cout << " : Found\n";
        else
            cout << "Not Found\n";
    }

    return 0;
}

/*
VIVA NOTES:

1. A Quadtree is a tree in which every node can have at most
   four children.

2. NE = North-East, NW = North-West,
   SE = South-East, SW = South-West.

3. Each node stores a point (x, y).

4. Insertion compares the new point with the current node
   and selects one of the four quadrants.

5. Boundary rule used here:
   If x equals the node's x-coordinate, it goes East.
   If y equals the node's y-coordinate, it goes North.
   Therefore, equality in both coordinates goes NE.

6. Duplicate points are ignored.

7. Search follows only one quadrant at each level.

8. Time complexity:
   Average: depends on tree depth.
   Worst case: O(n).
*/
