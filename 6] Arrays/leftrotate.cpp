#include <iostream>
#include <vector>
#include <algorithm> // for reverse, swap
using namespace std;

// ============================================================================
// LEETCODE 189: ROTATE ARRAY RIGHT BY K STEPS (ALL APPROACHES)
// ============================================================================
// Problem: Given an array 'nums' of size 'n', rotate it to the right by 'k' steps.
// Example: nums = [1, 2, 3, 4, 5, 6, 7], k = 3  ->  [5, 6, 7, 1, 2, 3, 4]
//
// KEY TAKEAWAYS:
// 1. Modulo Normalization: Rotating by 'n' restores the original array, so ALWAYS
//    compute 'k = k % n' first (handles k >= n cleanly).
// 2. Approach Comparison:
//    - Approach 1 (Brute Force - 1-by-1):  O(N * k) Time | O(1) Space -> TLE on large inputs.
//    - Approach 2 (Better - Temp Array):   O(N) Time     | O(k) Space -> Fast, uses extra memory.
//    - Approach 3 (Optimal - 3 Reversals): O(N) Time     | O(1) Space -> Best interview solution.
// 3. Left Rotation Variation (For Reference):
//    - Index formula: temp[(i + n - k) % n] = nums[i]
//    - Reversal steps: reverse(0, k-1) -> reverse(k, n-1) -> reverse(0, n-1)

// ============================================================================
// APPROACH 1: BRUTE FORCE (Rotate Right by 1 Step, K Times)
// Time: O(N * k) | Space: O(1)
// ============================================================================
void rotateBrute(vector<int>& nums, int k) {
    int n = nums.size();
    if (n <= 1) return;

    k = k % n;
    for (int step = 0; step < k; step++) {
        int last = nums[n - 1]; // Save the last element
        // Shift all elements [0 ... n-2] one position to the right (backwards!)
        for (int i = n - 1; i > 0; i--) {
            nums[i] = nums[i - 1];
        }
        nums[0] = last; // Place saved last element at index 0
    }
}

// ============================================================================
// APPROACH 2: BETTER (Temporary Array)
// Time: O(N + k) = O(N) | Space: O(k)
// ============================================================================
void rotateBetterTemp(vector<int>& nums, int k) {
    int n = nums.size();
    if (n <= 1) return;

    k = k % n;
    if (k == 0) return;

    // Step 1: Store the last 'k' elements [n - k ... n - 1] in temp
    vector<int> temp(k);
    for (int i = 0; i < k; i++) {
        temp[i] = nums[n - k + i];
    }

    // Step 2: Shift the first (n - k) elements rightward by 'k' (MUST go backwards!)
    for (int i = n - k - 1; i >= 0; i--) {
        nums[i + k] = nums[i];
    }

    // Step 3: Copy the saved 'k' elements back to the front [0 ... k - 1]
    for (int i = 0; i < k; i++) {
        nums[i] = temp[i];
    }
}

// ============================================================================
// APPROACH 3: OPTIMAL (3-Reversal Algorithm — In-Place)
// Time: O(2N) = O(N) | Space: O(1)
// ============================================================================
void customReverse(vector<int>& arr, int left, int right) {
    while (left < right) {
        swap(arr[left], arr[right]);
        left++;
        right--;
    }
}

class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        int n = nums.size();
        if (n <= 1) return;

        k = k % n;
        if (k == 0) return;

        // Using STL std::reverse (half-open intervals [first, last)):
        reverse(nums.begin(), nums.end());         // 1. Reverse entire array
        reverse(nums.begin(), nums.begin() + k);   // 2. Reverse first k elements
        reverse(nums.begin() + k, nums.end());     // 3. Reverse remaining n - k elements

        // Or using customReverse (inclusive indices):
        // customReverse(nums, 0, n - 1);
        // customReverse(nums, 0, k - 1);
        // customReverse(nums, k, n - 1);
    }
};

int main() {
    int n, k;
    cin >> n >> k;

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    Solution sol;
    sol.rotate(nums, k); // Calls Optimal 3-Reversal Approach

    for (int x : nums) {
        cout << x << " ";
    }
    cout << endl;
    return 0;
}