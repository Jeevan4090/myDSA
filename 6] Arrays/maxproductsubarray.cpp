#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Time Complexity : O(n) -> Single pass through the array
// Space Complexity: O(1) -> Only tracks running max, min, and global result
int maxProductDP(const vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    int currMax = nums[0];
    int currMin = nums[0];
    int ans = nums[0];

    for (int i = 1; i < n; ++i) {
        // If nums[i] is negative, multiplying swaps max and min roles
        if (nums[i] < 0) {
            swap(currMax, currMin);
        }

        // Either start a new subarray at nums[i] or extend the previous subarray
        currMax = max(nums[i], currMax * nums[i]);
        currMin = min(nums[i], currMin * nums[i]);

        ans = max(ans, currMax);
    }

    return ans;
}