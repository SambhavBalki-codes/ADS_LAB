
#include <bits/stdc++.h>
using namespace std;

// Lomuto partition using the last element as pivot
int partition(vector<int>& a, int low, int high) {
    int pivot = a[high];
    int i = low - 1;

    for(int j = low; j < high; j++) {
        if(a[j] <= pivot) {
            i++;
            swap(a[i], a[j]);
        }
    }

    swap(a[i + 1], a[high]);

    return i + 1;
}

int main() {
    int n;
    cin >> n;

    vector<int> a(n);

    for(int i = 0; i < n; i++)
        cin >> a[i];

    int p = partition(a, 0, n - 1);

    cout << "After partition: ";

    for(int i = 0; i < n; i++)
        cout << a[i] << " ";

    cout << "\n";

    cout << "Pivot " << a[p] << " at index " << p << "\n";

    return 0;
}
