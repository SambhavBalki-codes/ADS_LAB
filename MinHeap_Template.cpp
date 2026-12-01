
#include <bits/stdc++.h>
using namespace std;

// Move an element downward to maintain min heap property
void siftDown(vector<int> &a, int n, int i)
{
  int smallest = i;
  int l = 2 * i + 1;
  int r = 2 * i + 2;

  if (l < n && a[l] < a[smallest])
    smallest = l;

  if (r < n && a[r] < a[smallest])
    smallest = r;

  if (smallest != i)
  {
    swap(a[i], a[smallest]);
    siftDown(a, n, smallest);
  }
}

// Move an element upward to maintain min heap property
void siftUp(vector<int> &a, int i)
{
  while (i > 0)
  {
    int p = (i - 1) / 2;

    if (a[p] <= a[i])
      break;

    swap(a[p], a[i]);
    i = p;
  }
}

// Build min heap from an array
void buildHeap(vector<int> &a)
{
  int n = a.size();

  for (int i = n / 2 - 1; i >= 0; i--)
    siftDown(a, n, i);
}

// Insert an element into min heap
void insertHeap(vector<int> &a, int x)
{
  a.push_back(x);
  siftUp(a, a.size() - 1);
}

// Get minimum element
int getMin(vector<int> &a)
{
  if (a.empty())
    return -1;

  return a[0];
}

// Delete minimum element
void deleteMin(vector<int> &a)
{
  if (a.empty())
    return;

  a[0] = a.back();
  a.pop_back();

  if (!a.empty())
    siftDown(a, a.size(), 0);
}

// Print heap
void printHeap(vector<int> &a)
{
  for (int x : a)
    cout << x << " ";

  cout << "\n";
}

int main()
{
  vector<int> a;
  int n;
  cin >> n;

  // Build min heap
  for (int i = 0; i < n; i++)
  {
    int x;
    cin >> x;
    a.push_back(x);
  }

  buildHeap(a);

  cout << "Min Heap: ";
  printHeap(a);

  // Insert an element
  int x;
  cin >> x;

  insertHeap(a, x);

  cout << "After insertion: ";
  printHeap(a);

  // Get minimum
  cout << "Minimum: " << getMin(a) << "\n";

  // Delete minimum
  deleteMin(a);

  cout << "After deleting minimum: ";
  printHeap(a);

  return 0;
}

/*
VIVA NOTES:

1. Min Heap is a complete binary tree in which every
   parent is smaller than or equal to its children.

2. Root contains the minimum element.

3. For an array representation (0-based indexing):
   Parent = (i - 1) / 2
   Left child = 2 * i + 1
   Right child = 2 * i + 2

4. siftUp():
   Moves an element upward after insertion.

5. siftDown():
   Moves an element downward after deletion or heap building.

6. buildHeap(): O(n)
7. Insertion: O(log n)
8. Delete minimum: O(log n)
9. Get minimum: O(1)

10. Unlike a sorted array, a heap does not store all
    elements in sorted order.
*/
