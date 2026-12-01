
#include <bits/stdc++.h>
using namespace std;

void siftDown(vector<int>& a, int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if(l < n && a[l] > a[largest])
        largest = l;

    if(r < n && a[r] > a[largest])
        largest = r;

    if(largest != i) {
        swap(a[i], a[largest]);
        siftDown(a, n, largest);
    }
}

void siftUp(vector<int>& a, int i) {
    while(i > 0) {
        int p = (i - 1) / 2;

        if(a[i] > a[p]) {
            swap(a[i], a[p]);
            i = p;
        }
        else
            break;
    }
}

// Bottom-up heap construction - O(n)
void buildHeap(vector<int>& a) {
    int n = a.size();

    for(int i = n / 2 - 1; i >= 0; i--)
        siftDown(a, n, i);
}

// Insert a new element - O(log n)
void insertHeap(vector<int>& a, int x) {
    a.push_back(x);
    siftUp(a, a.size() - 1);
}

// Delete maximum element - O(log n)
void deleteMax(vector<int>& a) {
    if(a.empty()) return;

    a[0] = a.back();
    a.pop_back();

    if(!a.empty())
        siftDown(a, a.size(), 0);
}

// Get maximum element - O(1)
int getMax(vector<int>& a) {
    if(a.empty()) return -1;
    return a[0];
}

// Print heap
void printHeap(vector<int>& a) {
    for(int x : a)
        cout << x << " ";
    cout << "\n";
}

int main() {
    int n;
    cin >> n;

    vector<int> a(n);

    for(int i = 0; i < n; i++)
        cin >> a[i];

    buildHeap(a);

    cout << "Max Heap: ";
    printHeap(a);

    insertHeap(a, 50);

    cout << "After Insertion: ";
    printHeap(a);

    deleteMax(a);

    cout << "After Deletion: ";
    printHeap(a);

    cout << "Maximum: " << getMax(a) << "\n";

    return 0;
}

/*
MAX HEAP:
- Parent is always greater than or equal to its children.
- Root contains the maximum element.

BOTTOM-UP CONSTRUCTION:
- Uses siftDown.
- Starts from index n/2 - 1.
- Time Complexity: O(n).

REPEATED INSERTION:
- Uses siftUp.
- Inserts elements one by one.
- Time Complexity: O(n log n).

SIFT DOWN:
- Moves an element towards the bottom.
- Used in heap construction and deletion.

SIFT UP:
- Moves an element towards the root.
- Used during insertion.

INSERTION: O(log n)
DELETION: O(log n)
GET MAX: O(1)
BUILD HEAP: O(n)
*/
