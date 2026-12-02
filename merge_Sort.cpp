
#include <bits/stdc++.h>
using namespace std;

// Merge two sorted subarrays:
// a[l...mid] and a[mid+1...r]
void merge(vector<int>& a, int l, int mid, int r) {
    vector<int> temp;

    int i = l;
    int j = mid + 1;

    // Compare elements from both halves and insert
    // the smaller element into the temporary array.
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            temp.push_back(a[i]);
            i++;
        }
        else {
            temp.push_back(a[j]);
            j++;
        }
    }

    // Copy remaining elements from the left half.
    while (i <= mid) {
        temp.push_back(a[i]);
        i++;
    }

    // Copy remaining elements from the right half.
    while (j <= r) {
        temp.push_back(a[j]);
        j++;
    }

    // Copy merged elements back into the original array.
    for (int k = 0; k < temp.size(); k++) {
        a[l + k] = temp[k];
    }
}

// Divide the array into two halves and sort them recursively.
void mergeSort(vector<int>& a, int l, int r) {
    if (l >= r) return;

    int mid = l + (r - l) / 2;

    mergeSort(a, l, mid);
    mergeSort(a, mid + 1, r);

    merge(a, l, mid, r);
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

    mergeSort(a, 0, n - 1);

    cout << "Sorted Array: ";
    display(a);

    return 0;
}
