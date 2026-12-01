#include <iostream>
#include <vector>
#include <algorithm> // for swap
using namespace std;

// ============================================================================
// SELECTION SORT — O(N^2) All Cases | O(1) Auxiliary Space
// ============================================================================
// Core Idea:
// Divide the array into a sorted left part [0 ... i-1] and unsorted right part [i ... n-1].
// On each pass, scan the entire unsorted part to find the index of the MINIMUM element,
// and swap it with arr[i].
//
// KEY TAKEAWAYS:
// 1. Time Complexity: O(N^2) in ALL cases (Best, Average, AND Worst).
//    - Even if the array is already sorted, it still scans the remaining elements on
//      every pass (total comparisons = N*(N-1)/2).
// 2. Space Complexity: O(1) — in-place sorting.
// 3. Minimum Writes Advantage: Performs at most (N - 1) swaps total (O(N) writes),
//    which is useful when memory writes are expensive (e.g., EEPROM/flash memory).
// 4. Stability: Selection Sort is UNSTABLE by default because long-distance swaps can
//    jump an element over an equal element (e.g., [4a, 4b, 2] -> swaps 4a with 2 -> [2, 4b, 4a]).
// 5. Loop Bounds: Outer loop stops at (n - 2) because once the first (n - 1) elements
//    are placed, the last element is automatically in its right spot.

void selectionSort(vector<int>& arr, int n) {
    // Outer loop: 'i' is the position where the next smallest element will be placed
    for (int i = 0; i <= n - 2; i++) {
        int minIdx = i; // Assume current index holds the minimum

        // Find the index of the actual minimum element in unsorted range [i ... n-1]
        for (int j = i + 1; j <= n - 1; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }

        // Place the minimum element at index 'i'
        if (minIdx != i) {
            swap(arr[i], arr[minIdx]);
        }
    }
}

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    selectionSort(arr, n);

    for (int x : arr) {
        cout << x << " ";
    }
    cout << endl;
    return 0;
}