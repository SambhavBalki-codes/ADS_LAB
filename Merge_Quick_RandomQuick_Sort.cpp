
#include <bits/stdc++.h>
using namespace std;

long long comp;

// Merge Sort
void mergeArray(vector<int>& a, int l, int mid, int r) {
    vector<int> temp;
    int i = l, j = mid + 1;

    while(i <= mid && j <= r) {
        comp++;

        if(a[i] <= a[j])
            temp.push_back(a[i++]);
        else
            temp.push_back(a[j++]);
    }

    while(i <= mid)
        temp.push_back(a[i++]);

    while(j <= r)
        temp.push_back(a[j++]);

    for(int k = 0; k < temp.size(); k++)
        a[l + k] = temp[k];
}

void mergeSort(vector<int>& a, int l, int r) {
    if(l >= r) return;

    int mid = (l + r) / 2;

    mergeSort(a, l, mid);
    mergeSort(a, mid + 1, r);
    mergeArray(a, l, mid, r);
}

// Lomuto Partition
int partition(vector<int>& a, int l, int r) {
    int pivot = a[r];
    int i = l - 1;

    for(int j = l; j < r; j++) {
        comp++;

        if(a[j] <= pivot) {
            i++;
            swap(a[i], a[j]);
        }
    }

    swap(a[i + 1], a[r]);
    return i + 1;
}

// Quick Sort
void quickSort(vector<int>& a, int l, int r) {
    if(l < r) {
        int p = partition(a, l, r);
        quickSort(a, l, p - 1);
        quickSort(a, p + 1, r);
    }
}

// Randomized Quick Sort
int randomPartition(vector<int>& a, int l, int r) {
    int p = l + rand() % (r - l + 1);
    swap(a[p], a[r]);
    return partition(a, l, r);
}

void randomQuickSort(vector<int>& a, int l, int r) {
    if(l < r) {
        int p = randomPartition(a, l, r);
        randomQuickSort(a, l, p - 1);
        randomQuickSort(a, p + 1, r);
    }
}

// Measure and print results
void runSort(string name, vector<int> a, int type) {
    comp = 0;

    auto start = chrono::high_resolution_clock::now();

    if(type == 1)
        mergeSort(a, 0, a.size() - 1);
    else if(type == 2)
        quickSort(a, 0, a.size() - 1);
    else
        randomQuickSort(a, 0, a.size() - 1);

    auto stop = chrono::high_resolution_clock::now();

    double time = chrono::duration<double, milli>(stop - start).count();

    cout << left << setw(23) << name
         << setw(15) << fixed << setprecision(2) << time
         << comp << "\n";
}

int main() {
    srand(42);

    int n = 100000;

    vector<int> randomArray(n);

    for(int i = 0; i < n; i++)
        randomArray[i] = rand();

    vector<int> sortedArray = randomArray;
    sort(sortedArray.begin(), sortedArray.end());

    vector<int> nearlySorted = sortedArray;

    for(int i = 0; i < n / 100; i++) {
        int x = rand() % n;
        int y = rand() % n;
        swap(nearlySorted[x], nearlySorted[y]);
    }

    cout << left << setw(23) << "Algorithm"
         << setw(15) << "Time(ms)"
         << "Comparisons\n";

    cout << "\nRandom Input:\n";
    runSort("Merge Sort", randomArray, 1);
    runSort("Quick Sort", randomArray, 2);
    runSort("Randomized Quick Sort", randomArray, 3);

    cout << "\nSorted Input:\n";
    runSort("Merge Sort", sortedArray, 1);
    runSort("Quick Sort", sortedArray, 2);
    runSort("Randomized Quick Sort", sortedArray, 3);

    cout << "\nNearly Sorted Input:\n";
    runSort("Merge Sort", nearlySorted, 1);
    runSort("Quick Sort", nearlySorted, 2);
    runSort("Randomized Quick Sort", nearlySorted, 3);

    return 0;
}




/*
DIFFERENCE BETWEEN THREE SORTING ALGORITHMS:

1. MERGE SORT:
   - Divides array into two halves.
   - Sorts both halves recursively.
   - Merges the sorted halves.
   - Time Complexity: O(n log n) in all cases.
   - Requires extra space: O(n).
   - Stable sorting algorithm.

2. QUICK SORT:
   - Uses the last element as pivot.
   - Places smaller elements on the left and larger on the right.
   - Recursively sorts both partitions.
   - Best/Average: O(n log n).
   - Worst: O(n^2), especially for sorted arrays.
   - Usually in-place and not stable.

3. RANDOMIZED QUICK SORT:
   - Selects a random element as pivot.
   - Swaps it with the last element and applies Lomuto partition.
   - Reduces the chance of consistently bad partitions.
   - Expected Time: O(n log n).
   - Worst: O(n^2).
   - Usually in-place and not stable.

MAIN DIFFERENCE:
   - Merge Sort uses merging.
   - Quick Sort uses the last element as pivot.
   - Randomized Quick Sort uses a random pivot.
*/