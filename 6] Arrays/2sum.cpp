#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

class Solution {
public:
    // 1. BRUTE FORCE: Check every possible pair
    // Time: O(N^2) | Space: O(1)
    vector<int> twoSumBrute(vector<int>& nums, int target) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (nums[i] + nums[j] == target) {
                    return {i, j};
                }
            }
        }
        return {};
    }

    // 2. BETTER: Store {value, original_index}, sort, and use two pointers
    // Time: O(N log N) | Space: O(N)
    vector<int> twoSumBetter(vector<int>& nums, int target) {
        int n = nums.size();
        vector<pair<int, int>> arr;
        for (int i = 0; i < n; i++) {
            arr.push_back({nums[i], i});
        }

        sort(arr.begin(), arr.end()); // Sorts by value

        int left = 0, right = n - 1;
        while (left < right) {
            int sum = arr[left].first + arr[right].first;
            if (sum == target) {
                return {arr[left].second, arr[right].second};
            } else if (sum < target) {
                left++;
            } else {
                right--;
            }
        }
        return {};
    }

    // 3. OPTIMAL: Single-pass Hash Map storing {value, index}
    // Time: O(N) average | Space: O(N)
    vector<int> twoSumOptimal(vector<int>& nums, int target) {
        unordered_map<int, int> mpp;
        for (int i = 0; i < nums.size(); i++) {
            int rem = target - nums[i];
            if (mpp.find(rem) != mpp.end()) {
                return {mpp[rem], i};
            }
            mpp[nums[i]] = i;
        }
        return {};
    }

    // Default LeetCode entry point calling the optimal method
    vector<int> twoSum(vector<int>& nums, int target) {
        return twoSumOptimal(nums, target);
    }
};