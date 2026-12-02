
#include <bits/stdc++.h>
using namespace std;

// Selection Sort: Finds the minimum element from the
// unsorted portion and places it at the beginning.
void selectionSort(vector<int>& a) {
    int n = a.size();

    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;

        // Find the index of the minimum element.
        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[minIndex]) {
                minIndex = j;
            }
        }

        // Place the minimum element at its correct position.
        swap(a[i], a[minIndex]);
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

    selectionSort(a);

    cout << "Sorted Array: ";
    display(a);

    return 0;
}
