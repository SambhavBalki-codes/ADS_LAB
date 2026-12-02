
#include <bits/stdc++.h>
using namespace std;

// Insertion Sort: Builds a sorted portion of the array
// by inserting each element into its correct position.
void insertionSort(vector<int>& a) {
    int n = a.size();

    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;

        // Shift all elements greater than key one position right.
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }

        // Insert key at its correct position.
        a[j + 1] = key;
    }
}

// Print the array
void display(vector<int>& a) {
    for (int x : a) {
        cout << x << " ";
    }
    cout << "\n";
}

int main() {
    int n;
    cin >> n;

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    insertionSort(a);

    cout << "Sorted Array: ";
    display(a);

    return 0;
}
