#include <iostream>
#include <vector>
#include <algorithm> // for swap
using namespace std;

// ============================================================================
// QUICK SORT — O(N log N) Best/Avg | O(N^2) Worst | O(1) Auxiliary Space
// ============================================================================
// Core Idea (Divide & Conquer):
// 1. PARTITION: Pick a 'pivot' element (here, arr[low]). Place it in its exact final
//    sorted position such that all elements <= pivot are on its left, and all
//    elements > pivot are on its right.
// 2. RECURSE: Recursively sort the left subarray [low ... pIndex - 1] and right
//    subarray [pIndex + 1 ... high].
//
// KEY TAKEAWAYS:
// 1. Time Complexity:
//    - Best & Average Case: O(N log N) (balanced partitions split array roughly in half).
//    - Worst Case: O(N^2) — happens when the pivot is always the smallest or largest
//      element (e.g., already-sorted or reverse-sorted array with first/last pivot).
//      (Fix in practice: pick a random pivot or median-of-three.)
// 2. Space Complexity: O(1) auxiliary space (in-place — unlike Merge Sort's O(N) temp array),
//    plus O(log N) average / O(N) worst recursion call stack space.
// 3. Stability: Quick Sort is UNSTABLE because long-range swaps across the pivot
//    scramble the relative order of equal elements.
// 4. Why Faster Than Merge Sort in Practice: Better CPU cache locality (in-place access)
//    and zero heap allocations during recursion.

int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[low]; // Choose first element as pivot
    int i = low;
    int j = high;

    while (i < j) {
        // Find the first element from the left that is strictly GREATER than pivot
        // Guard 'i <= high - 1' prevents out-of-bounds if pivot is the largest element
        while (arr[i] <= pivot && i <= high - 1) {
            i++;
        }

        // Find the first element from the right that is SMALLER THAN OR EQUAL TO pivot
        // Guard 'j >= low + 1' prevents out-of-bounds if pivot is the smallest element
        while (arr[j] > pivot && j >= low + 1) {
            j--;
        }

        // Swap out-of-place elements on wrong sides of the pivot
        if (i < j) {
            swap(arr[i], arr[j]);
        }
    }

    // Place pivot into its exact sorted position (where 'j' stopped)
    swap(arr[low], arr[j]);
    return j; // Return pivot's final partition index
}

void quickSort(vector<int>& arr, int low, int high) {
    // Base Case: 0 or 1 element is already sorted
    if (low >= high) return;

    int pIndex = partition(arr, low, high);

    // Note: arr[pIndex] is already in its final sorted spot, so exclude it!
    quickSort(arr, low, pIndex - 1);   // Sort left subarray
    quickSort(arr, pIndex + 1, high);  // Sort right subarray
}

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    quickSort(arr, 0, n - 1);

    for (int x : arr) {
        cout << x << " ";
    }
    cout << endl;
    return 0;
}