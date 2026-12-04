#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

class Solution {
public:
    // 1. BRUTE FORCE: Generate all subarrays [i..j] and sum elements with k
    // Time: O(N^3) | Space: O(1)
    int maxSubArrayBrute(vector<int>& nums) {
        int n = nums.size();
        int maxi = INT_MIN;

        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                int sum = 0;
                for (int k = i; k <= j; k++) {
                    sum += nums[k];
                }
                maxi = max(maxi, sum);
            }
        }
        return maxi;
    }

    // 2. BETTER: Fix start index i and accumulate sum as j moves right
    // Time: O(N^2) | Space: O(1)
    int maxSubArrayBetter(vector<int>& nums) {
        int n = nums.size();
        int maxi = INT_MIN;

        for (int i = 0; i < n; i++) {
            int sum = 0;
            for (int j = i; j < n; j++) {
                sum += nums[j];
                maxi = max(maxi, sum);
            }
        }
        return maxi;
    }

    // 3A. OPTIMAL: Kadane's Algorithm (Returns Maximum Sum)
    // Time: O(N) | Space: O(1)
    int maxSubArrayOptimal(vector<int>& nums) {
        int maxi = INT_MIN;
        int sum = 0;

        for (int i = 0; i < nums.size(); i++) {
            sum += nums[i];

            if (sum > maxi) {
                maxi = sum;
            }

            // Discard negative prefix because it reduces future sums
            if (sum < 0) {
                sum = 0;
            }
        }
        return maxi;
    }

    // 3B. OPTIMAL FOLLOW-UP: Kadane's Algorithm (Returns the Actual Subarray)
    // Time: O(N) | Space: O(1) auxiliary
    vector<int> maxSubArrayPrint(vector<int>& nums) {
        int maxi = INT_MIN;
        int sum = 0;
        int start = 0, ansStart = -1, ansEnd = -1;

        for (int i = 0; i < nums.size(); i++) {
            if (sum == 0) start = i;

            sum += nums[i];

            if (sum > maxi) {
                maxi = sum;
                ansStart = start;
                ansEnd = i;
            }

            if (sum < 0) {
                sum = 0;
            }
        }

        vector<int> result;
        for (int i = ansStart; i <= ansEnd; i++) {
            result.push_back(nums[i]);
        }
        return result;
    }

    // Default LeetCode entry point calling the optimal method
    int maxSubArray(vector<int>& nums) {
        return maxSubArrayOptimal(nums);
    }
};