#include <iostream>
#include <vector>
#include <algorithm> // for swap
using namespace std;

// ============================================================================
// INSERTION SORT — O(N^2) Worst/Avg | O(N) Best | O(1) Auxiliary Space
// ============================================================================
// Core Idea:
// Treat the left portion [0 ... i-1] as already sorted. Take the current element
// at index 'i' and shift/swap it leftward until it sits in its exact sorted spot
// (just like sorting playing cards in your hand).
//
// KEY TAKEAWAYS:
// 1. Time Complexity:
//    - Worst & Average Case: O(N^2) (e.g., reverse-sorted array, where every element
//      travels all the way back to index 0).
//    - Best Case: O(N) on an already-sorted (or nearly-sorted) array because the
//      inner 'while' loop immediately fails on the first check (0 swaps!).
// 2. Space Complexity: O(1) — in-place sorting.
// 3. Stability: Insertion Sort is a STABLE sort because we shift only when
//    arr[j - 1] > arr[j] (strictly greater), preserving equal elements' order.
// 4. Real-World Advantage: Faster than Merge/Quick Sort on tiny arrays (N <= 16-32)
//    and nearly-sorted data — C++ std::sort (Introsort) switches to Insertion Sort
//    for small subarrays!

void insertionSort(vector<int>& arr, int n) {
    // Outer loop: start from i = 1 (a 1-element prefix [0] is trivially sorted)
    for (int i = 1; i < n; i++) {
        int j = i;

        // Move arr[j] leftward as long as the element before it is strictly greater
        // Guard 'j > 0' MUST come first so 'arr[j - 1]' never goes out of bounds
        while (j > 0 && arr[j - 1] > arr[j]) {
            swap(arr[j - 1], arr[j]);
            j--;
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

    insertionSort(arr, n);

    for (int x : arr) {
        cout << x << " ";
    }
    cout << endl;
    return 0;
}