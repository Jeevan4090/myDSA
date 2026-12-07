#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <climits>
using namespace std;

/* ============================================================================
   PROBLEM VARIANT A: Striver A2Z / GFG ("Merge Without Extra Space")
   - arr1 has size n, arr2 has size m (NO trailing zeros in arr1).
   - Goal: First n smallest elements in arr1 (sorted), remaining m in arr2 (sorted).
   ============================================================================ */

// ----------------------------------------------------------------------------
// 1. BRUTE FORCE (Extra Array)
// Intuition: Standard two-pointer merge into a temp array of size (n + m),
//            then copy the first n elements back to arr1 and rest to arr2.
// Time:  O(n + m) + O(n + m)
// Space: O(n + m) -> Violates O(1) space requirement
// ----------------------------------------------------------------------------
void mergeBruteForce(vector<long long>& arr1, vector<long long>& arr2, int n, int m) {
    vector<long long> temp(n + m);
    int left = 0, right = 0, idx = 0;

    while (left < n && right < m) {
        if (arr1[left] <= arr2[right]) {
            temp[idx++] = arr1[left++];
        } else {
            temp[idx++] = arr2[right++];
        }
    }
    while (left < n) temp[idx++] = arr1[left++];
    while (right < m) temp[idx++] = arr2[right++];

    for (int i = 0; i < n + m; i++) {
        if (i < n) arr1[i] = temp[i];
        else arr2[i - n] = temp[i];
    }
}

// ----------------------------------------------------------------------------
// 2. OPTIMAL APPROACH 1: Two-Pointer Swap + Sort
// Intuition: Compare largest of arr1 (n-1) with smallest of arr2 (0).
//            Swap while arr1[left] > arr2[right] so smaller items move to arr1
//            and larger items move to arr2. Once ordered by partition, sort both.
// Time:  O(min(n, m)) + O(n log n) + O(m log m)
// Space: O(1)
// ----------------------------------------------------------------------------
void mergeOptimalSwapSort(vector<long long>& arr1, vector<long long>& arr2, int n, int m) {
    int left = n - 1;   // Largest element in arr1
    int right = 0;      // Smallest element in arr2

    while (left >= 0 && right < m) {
        if (arr1[left] > arr2[right]) {
            swap(arr1[left], arr2[right]);
            left--;
            right++;
        } else {
            // Since both arrays are sorted, no further elements need swapping
            break;
        }
    }

    sort(arr1.begin(), arr1.end());
    sort(arr2.begin(), arr2.end());
}

// ----------------------------------------------------------------------------
// 3. OPTIMAL APPROACH 2: Gap Method (Shell Sort Intuition)
// Intuition: Treat [arr1 | arr2] as one virtual array of length len = n + m.
//            Compare elements at distance `gap = ceil(len / 2.0)` and swap if
//            out of order. Halve gap (ceil) each pass until gap == 1 completes.
// Time:  O((n + m) * log2(n + m))
// Space: O(1) -> Best if interviewer forbids built-in sort()
// ----------------------------------------------------------------------------
void swapIfGreater(vector<long long>& arr1, vector<long long>& arr2, int ind1, int ind2) {
    if (arr1[ind1] > arr2[ind2]) {
        swap(arr1[ind1], arr2[ind2]);
    }
}

void mergeOptimalGap(vector<long long>& arr1, vector<long long>& arr2, int n, int m) {
    int len = n + m;
    int gap = (len / 2) + (len % 2); // Equivalent to ceil(len / 2.0)

    while (gap > 0) {
        int left = 0;
        int right = left + gap;

        while (right < len) {
            if (left < n && right >= n) {
                // Case 1: left is in arr1, right is in arr2
                swapIfGreater(arr1, arr2, left, right - n);
            } else if (left >= n) {
                // Case 2: both left and right are in arr2
                swapIfGreater(arr2, arr2, left - n, right - n);
            } else {
                // Case 3: both left and right are in arr1
                swapIfGreater(arr1, arr1, left, right);
            }
            left++;
            right++;
        }

        if (gap == 1) break;
        gap = (gap / 2) + (gap % 2); // Halve gap using ceiling division
    }
}

/* ============================================================================
   PROBLEM VARIANT B: LeetCode 88 ("Merge Sorted Array")
   - nums1 has size (m + n) with m valid elements + n trailing zeros.
   - nums2 has size n.
   - Goal: Merge all (m + n) elements in-place inside nums1.
   ============================================================================ */

// ----------------------------------------------------------------------------
// 4. LEETCODE 88 OPTIMAL: Backward Three-Pointer Merge
// Intuition: Fill nums1 from the back (index m + n - 1) using the largest
//            remaining element from nums1[m-1] or nums2[n-1]. Since the back
//            of nums1 is empty zeros, we never overwrite unprocessed elements.
// Time:  O(m + n)
// Space: O(1)
// ----------------------------------------------------------------------------
void mergeLeetCode88(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    int i = m - 1;      // Last valid element in nums1
    int j = n - 1;      // Last element in nums2
    int k = m + n - 1;  // Last write position in nums1

    while (i >= 0 && j >= 0) {
        if (nums1[i] > nums2[j]) {
            nums1[k--] = nums1[i--];
        } else {
            nums1[k--] = nums2[j--];
        }
    }

    // Copy any leftover elements from nums2
    // (If i >= 0 remains, those nums1 elements are already in their sorted spots)
    while (j >= 0) {
        nums1[k--] = nums2[j--];
    }
}

// ============================================================================
// DRIVER CODE TO TEST ALL APPROACHES
// ============================================================================
int main() {
    // --- Test Variant A (GFG / Striver Sheet) ---
    vector<long long> a1 = {1, 4, 8, 10};
    vector<long long> a2 = {2, 3, 9};
    int n = a1.size(), m = a2.size();

    // Swap any of the three calls below to test:
    // mergeBruteForce(a1, a2, n, m);
    // mergeOptimalSwapSort(a1, a2, n, m);
    mergeOptimalGap(a1, a2, n, m);

    cout << "Variant A (GFG/Striver):\narr1: ";
    for (long long x : a1) cout << x << " ";
    cout << "\narr2: ";
    for (long long x : a2) cout << x << " ";
    cout << "\n\n";

    // --- Test Variant B (LeetCode 88) ---
    vector<int> nums1 = {1, 2, 3, 0, 0, 0};
    vector<int> nums2 = {2, 5, 6};
    mergeLeetCode88(nums1, 3, nums2, 3);

    cout << "Variant B (LeetCode 88):\nnums1: ";
    for (int x : nums1) cout << x << " ";
    cout << "\n";

    return 0;
}