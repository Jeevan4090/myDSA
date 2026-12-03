#include <iostream>
#include <vector>
#include <algorithm> // for max
using namespace std;

// ============================================================================
// LEETCODE 485: MAX CONSECUTIVE ONES — O(N) Time | O(1) Auxiliary Space
// ============================================================================
// Problem: Given a binary array 'nums' (containing only 0s and 1s), return the
// maximum number of consecutive 1s in the array.
// Example: nums = [1, 1, 0, 1, 1, 1]  ->  3
//
// Core Idea:
// Maintain two counters in a single pass:
// - 'cnt':  length of the current streak of 1s.
// - 'maxi': maximum streak seen so far.
// When nums[i] == 1, increment 'cnt' and update 'maxi = max(maxi, cnt)'.
// When nums[i] == 0, the streak breaks -> reset 'cnt = 0'.
//
// KEY TAKEAWAYS:
// 1. Time Complexity: O(N) — single linear scan through the array.
// 2. Space Complexity: O(1) — only two integer variables ('cnt' and 'maxi').
// 3. End-of-Array Streak Trap: Always update 'maxi = max(maxi, cnt)' INSIDE the
//    'if (nums[i] == 1)' branch (not only when hitting a 0). If the longest
//    streak reaches the very end of the array (e.g., [0, 1, 1, 1]), there is
//    no trailing 0 to trigger an update!
// 4. All-Zeroes Edge Case: For [0, 0, 0], 'maxi' starts at 0 and stays 0.

class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int maxi = 0;
        int cnt = 0;

        for (int i = 0; i < nums.size(); i++) {
            if (nums[i] == 1) {
                cnt++;
                maxi = max(maxi, cnt); // Update immediately so trailing 1s are never missed
            } else {
                cnt = 0;               // Reset current streak on 0
            }
        }

        return maxi;
    }
};

int main() {
    int n;
    cin >> n;

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    Solution sol;
    cout << sol.findMaxConsecutiveOnes(nums) << endl;
    return 0;
}