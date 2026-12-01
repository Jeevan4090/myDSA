#include <iostream>
#include <vector>
#include <algorithm> // for swap
using namespace std;

// ============================================================================
// BUBBLE SORT — O(N^2) Worst/Avg | O(N) Best | O(1) Auxiliary Space
// ============================================================================
// Core Idea:
// Repeatedly compare adjacent elements (arr[j] and arr[j + 1]) and swap them if
// they are in the wrong order. After each pass, the largest unsorted element
// "bubbles up" to its final sorted position at the end of the array.
//
// KEY TAKEAWAYS:
// 1. Time Complexity:
//    - Worst & Average Case: O(N^2) (e.g., reverse-sorted array).
//    - Best Case: O(N) when using the 'didSwap' optimization on an already-sorted array.
// 2. Space Complexity: O(1) — in-place sorting (no extra array needed).
// 3. Stability: Bubble Sort is a STABLE sort because we only swap when arr[j] > arr[j + 1]
//    (strictly greater, never '>='), keeping equal elements in their original order.
// 4. Inner Loop Bound Trap: Always stop inner loop at (j <= i - 1) or (j < n - 1 - step)
//    so (j + 1) never accesses out-of-bounds memory!

void bubbleSort(vector<int>& arr, int n) {
    // Outer loop: 'i' marks the boundary of the unsorted portion (shrinks from n-1 down to 1)
    for (int i = n - 1; i >= 1; i--) {
        bool didSwap = false; // Optimization flag to detect an already-sorted array

        // Inner loop: push the maximum element in [0 ... i] to index 'i'
        for (int j = 0; j <= i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                didSwap = true;
            }
        }

        // If no swaps occurred in the entire pass, the array is already sorted -> stop early!
        if (!didSwap) break;
    }
}

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    bubbleSort(arr, n);

    for (int x : arr) {
        cout << x << " ";
    }
    cout << endl;
    return 0;
}