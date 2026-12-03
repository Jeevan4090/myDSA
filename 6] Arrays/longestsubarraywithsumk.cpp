#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

// ============================================================================
// LONGEST SUBARRAY WITH SUM K (POSITIVES, ZEROS, AND NEGATIVES)
// ============================================================================
// KEY TAKEAWAYS:
// 1. Time Complexity:
//    - Using unordered_map: O(N) average (O(N^2) worst-case on anti-hash tests).
//    - Using map:           O(N log N) guaranteed in all cases.
// 2. Space Complexity: O(N) auxiliary space to store up to N prefix sums.
// 3. Zero/Negative Trap: ONLY insert 'mpp[sum] = i' if 'sum' is NOT already in
//    the map. Overwriting an earlier index shrinks future subarray lengths!
// 4. Note: This Prefix-Sum + Map approach is OPTIMAL when negatives exist.
//    If the array has ONLY positives & zeros, Two-Pointers/Sliding Window gets O(1) space.
//better
class Solution {
public:
    int longestSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        int maxLen = 0;
        long long sum = 0;
        unordered_map<long long, int> mpp; // prefixSum -> earliest index

        for (int i = 0; i < n; i++) {
            sum += nums[i];

            // Case 1: Subarray starting from index 0 to i has sum == k
            if (sum == k) {
                maxLen = max(maxLen, i + 1);
            }

            // Case 2: Check if (sum - k) appeared at an earlier index
            long long rem = sum - k;
            if (mpp.find(rem) != mpp.end()) {
                int len = i - mpp[rem];
                maxLen = max(maxLen, len);
            }

            // Store earliest occurrence ONLY (protects against 0s and negatives)
            if (mpp.find(sum) == mpp.end()) {
                mpp[sum] = i;
            }
        }

        return maxLen;
    }
};
//optimal
/*
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ============================================================================
// LONGEST SUBARRAY WITH SUM K — OPTIMAL TWO-POINTER / SLIDING WINDOW
// ============================================================================
// Constraint: Works ONLY when all elements are >= 0 (positives and zeros).
//             (If negatives exist, use Prefix Sum + HashMap instead.)
//
// Core Idea:
// Maintain a window [left ... right] with current window sum 'sum':
// 1. EXPAND: Add nums[right] to 'sum'.
// 2. SHRINK: While 'sum > k' (and left <= right), subtract nums[left] and move left++.
// 3. CHECK:  If 'sum == k', update mxlength = max(mxlength, right - left + 1).
//
// KEY TAKEAWAYS:
// 1. Time Complexity: O(2N) = O(N) — 'right' moves N times total, and 'left'
//    moves at most N times across the ENTIRE run (not N times per step!).
// 2. Space Complexity: O(1) — beats the HashMap approach's O(N) space.
// 3. Why Negatives Break This: Shrinking 'left' assumes removing an element
//    ALWAYS decreases 'sum'. With negative numbers, shrinking could actually
//    INCREASE 'sum', breaking the monotonic sliding-window invariant.

class Solution {
public:
    int longestSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        int left = 0, right = 0;
        long long sum = 0;
        int mxlength = 0;

        while (right < n) {
            // 1. Expand window to include nums[right]
            sum += nums[right];

            // 2. Shrink window from the left until sum <= k
            while (left <= right && sum > k) {
                sum -= nums[left];
                left++;
            }

            // 3. Check if current window [left ... right] has sum == k
            if (sum == k) {
                mxlength = max(mxlength, right - left + 1);
            }

            right++;
        }

        return mxlength;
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
    cout << sol.longestSubarray(nums, k) << endl;
    return 0;
}*/