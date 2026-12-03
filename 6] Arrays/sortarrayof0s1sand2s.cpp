#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    // 1. BRUTE FORCE: Sort the array using built-in sort
    // Time: O(N log N) | Space: O(log N) recursion stack
    void sortColorsBrute(vector<int>& nums) {
        sort(nums.begin(), nums.end());
    }

    // 2. BETTER: Count 0s, 1s, and 2s in pass 1, overwrite array in pass 2
    // Time: O(2N) | Space: O(1)
    void sortColorsBetter(vector<int>& nums) {
        int count0 = 0, count1 = 0, count2 = 0;

        // Pass 1: Count occurrences
        for (int num : nums) {
            if (num == 0) count0++;
            else if (num == 1) count1++;
            else count2++;
        }

        // Pass 2: Overwrite the array in sorted order
        int idx = 0;
        while (count0--) nums[idx++] = 0;
        while (count1--) nums[idx++] = 1;
        while (count2--) nums[idx++] = 2;
    }

    // 3. OPTIMAL: Dutch National Flag Algorithm (Single Pass)
    // Time: O(N) | Space: O(1)
    void sortColorsOptimal(vector<int>& nums) {
        int low = 0, mid = 0, high = nums.size() - 1;

        while (mid <= high) {
            if (nums[mid] == 0) {
                swap(nums[low++], nums[mid++]);
            } 
            else if (nums[mid] == 1) {
                mid++;
            } 
            else { // nums[mid] == 2
                swap(nums[mid], nums[high--]);
            }
        }
    }

    // Default LeetCode entry point calling the optimal method
    void sortColors(vector<int>& nums) {
        sortColorsOptimal(nums);
    }
};