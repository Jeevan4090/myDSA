#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
public:
    // 1. BRUTE FORCE: Count occurrences of every element using nested loops
    // Time: O(N^2) | Space: O(1)
    int majorityElementBrute(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            int count = 0;
            for (int j = 0; j < n; j++) {
                if (nums[j] == nums[i]) {
                    count++;
                }
            }
            if (count > n / 2) {
                return nums[i];
            }
        }
        return -1;
    }

    // 2. BETTER: Store frequencies in a Hash Map
    // Time: O(N) average, O(N^2) worst-case hash collision | Space: O(N)
    int majorityElementBetter(vector<int>& nums) {
        int n = nums.size();
        unordered_map<int, int> mpp; // {element, frequency}

        for (int num : nums) {
            mpp[num]++;
            if (mpp[num] > n / 2) {
                return num;
            }
        }
        return -1;
    }

    // 3. OPTIMAL: Boyer-Moore Voting Algorithm
    // Time: O(N) | Space: O(1)
    int majorityElementOptimal(vector<int>& nums) {
        int count = 0;
        int candidate = 0;

        // Pass 1: Find potential majority candidate
        for (int num : nums) {
            if (count == 0) {
                candidate = num;
            }
            if (num == candidate) {
                count++;
            } else {
                count--;
            }
        }

        // Pass 2 (Optional on LeetCode, mandatory if majority is NOT guaranteed):
        // Verify that 'candidate' actually occurs > n / 2 times
        int verifyCount = 0;
        for (int num : nums) {
            if (num == candidate) verifyCount++;
        }
        if (verifyCount > nums.size() / 2) {
            return candidate;
        }

        return -1;
    }

    // Default LeetCode entry point calling the optimal method
    int majorityElement(vector<int>& nums) {
        return majorityElementOptimal(nums);
    }
};