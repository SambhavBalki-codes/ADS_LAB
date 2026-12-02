
#include <bits/stdc++.h>
using namespace std;

// Bubble Sort: Repeatedly compares adjacent elements
// and swaps them if they are in the wrong order.
void bubbleSort(vector<int>& a) {
    int n = a.size();

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        // After every pass, the largest unsorted element
        // reaches its correct position at the end.
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
        }

        // If no swap occurred, the array is already sorted.
        if (!swapped) break;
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

    bubbleSort(a);

    cout << "Sorted Array: ";
    display(a);

    return 0;
}
