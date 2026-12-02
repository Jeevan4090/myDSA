#include <iostream>
#include <vector>
#include <algorithm> // for is_sorted
using namespace std;

// ============================================================================
// CHECK IF ARRAY IS SORTED — O(N) Time | O(1) Auxiliary Space
// ============================================================================
// Core Idea:
// An array is sorted in non-decreasing order if every element is greater than
// or equal to the element immediately before it (arr[i] >= arr[i - 1]).
// Walk from index 1 to n - 1: if any adjacent pair violates this rule
// (arr[i] < arr[i - 1]), immediately return false.
//
// KEY TAKEAWAYS:
// 1. Time Complexity:
//    - Worst & Average Case: O(N) (when sorted, or unsorted near the very end).
//    - Best Case: O(1) (when the very first pair is out of order).
// 2. Space Complexity: O(1) — no extra memory needed.
// 3. Duplicate Handling Trap: Use '<' (not '<=') when checking for failure!
//    Equal adjacent elements like [1, 2, 2, 3] ARE considered sorted
//    (non-decreasing). Using '<=' would wrongly return false on duplicates.
// 4. Loop Bound Trap: Start at 'i = 1' (so 'arr[i - 1]' accesses index 0) OR
//    stop at 'i < n - 1' (when comparing 'arr[i] > arr[i + 1]') to avoid
//    out-of-bounds access.

bool isSorted(const vector<int>& arr, int n) {
    // Empty or single-element arrays are trivially sorted
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[i - 1]) {
            return false; // Found an inversion -> not sorted
        }
    }
    return true;
}

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // STL built-in equivalent (for reference): is_sorted(arr.begin(), arr.end())
    if (isSorted(arr, n)) {
        cout << "Sorted" << endl;
    } else {
        cout << "Not Sorted" << endl;
    }

    return 0;
}