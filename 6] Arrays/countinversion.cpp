#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

// ==============================================================================
// APPROACH 1: BRUTE FORCE
// ==============================================================================
// Time Complexity : O(n^2) -> Checks every possible pair (i, j) where i < j.
// Space Complexity: O(1)   -> Uses only a single counter variable.
// Modifies Input? : No
// ==============================================================================
long long countInversionsBruteForce(const vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    long long invCount = 0; // Use long long: max inversions = n*(n-1)/2 (can exceed 2^31-1)

    // Fix the left element at index i
    for (int i = 0; i < n; ++i) {
        // Scan all elements appearing strictly after index i
        for (int j = i + 1; j < n; ++j) {
            // Inversion condition: earlier element is strictly greater than later element
            if (arr[i] > arr[j]) {
                ++invCount;
            }
        }
    }

    return invCount;
}


// ==============================================================================
// APPROACH 2: MERGE SORT (DIVIDE & CONQUER - IN-PLACE INDEX BUFFER)
// ==============================================================================
// Time Complexity : O(n log n) -> log(n) recursion levels, O(n) merge per level.
// Space Complexity: O(n)       -> Single pre-allocated auxiliary vector 'temp'.
// Modifies Input? : No (operates on a copy so caller's array remains intact).
// ==============================================================================
long long mergeAndCount(vector<int>& arr, vector<int>& temp, int left, int mid, int right) {
    int i = left;      // Pointer for left sorted subarray  [left ... mid]
    int j = mid + 1;   // Pointer for right sorted subarray [mid+1 ... right]
    int k = left;      // Pointer for placement into temp buffer
    long long splitInv = 0;

    while (i <= mid && j <= right) {
        // Use '<=' so equal elements do NOT count as inversions
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            // CORE INSIGHT:
            // Both subarrays are already sorted. Because arr[i] > arr[j],
            // EVERY remaining element in the left subarray [i ... mid]
            // is also strictly greater than arr[j].
            temp[k++] = arr[j++];
            splitInv += (mid - i + 1);
        }
    }

    // Copy any remaining elements from the left half (no new inversions)
    while (i <= mid) {
        temp[k++] = arr[i++];
    }

    // Copy any remaining elements from the right half (no new inversions)
    while (j <= right) {
        temp[k++] = arr[j++];
    }

    // Write the merged sorted segment back into arr
    for (int idx = left; idx <= right; ++idx) {
        arr[idx] = temp[idx];
    }

    return splitInv;
}

long long mergeSortHelper(vector<int>& arr, vector<int>& temp, int left, int right) {
    // Base case: 0 or 1 element has 0 inversions
    if (left >= right) {
        return 0;
    }

    // Avoid (left + right) / 2 to prevent signed integer overflow
    int mid = left + (right - left) / 2;
    long long invCount = 0;

    // 1. DIVIDE: Count inversions inside left half and right half
    invCount += mergeSortHelper(arr, temp, left, mid);
    invCount += mergeSortHelper(arr, temp, mid + 1, right);

    // 2. CONQUER: Count cross-half (split) inversions while merging
    invCount += mergeAndCount(arr, temp, left, mid, right);

    return invCount;
}

long long countInversionsMergeSort(vector<int> arr) { // Passed by value to keep caller's vector intact
    int n = static_cast<int>(arr.size());
    if (n <= 1) return 0;

    vector<int> temp(n); // Single O(n) allocation reused across all recursion levels
    return mergeSortHelper(arr, temp, 0, n - 1);
}


// ==============================================================================
// DRIVER / VERIFICATION BLOCK
// ==============================================================================
int main() {
    vector<vector<int>> testCases = {
        {2, 4, 1, 3, 5},   // Expected: 3  -> (2,1), (4,1), (4,3)
        {5, 4, 3, 2, 1},   // Expected: 10 -> n*(n-1)/2 = 5*4/2 = 10 (worst case)
        {1, 2, 3, 4, 5},   // Expected: 0  -> already sorted (best case)
        {3, 3, 2, 1, 2}    // Expected: 7  -> handles duplicate values properly
    };

    for (const auto& nums : testCases) {
        long long bfAns = countInversionsBruteForce(nums);
        long long msAns = countInversionsMergeSort(nums);

        assert(bfAns == msAns);

        cout << "Array: [";
        for (size_t i = 0; i < nums.size(); ++i) {
            cout << nums[i] << (i + 1 < nums.size() ? ", " : "");
        }
        cout << "] | Brute Force: " << bfAns << " | Merge Sort: " << msAns << "\n";
    }

    return 0;
}