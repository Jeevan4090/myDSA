#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

/**
 * PROBLEM: 3Sum (LeetCode 15)
 * Given an integer array nums, return all unique triplets [nums[i], nums[j], nums[k]] 
 * such that i != j, i != k, and j != k, and nums[i] + nums[j] + nums[k] == 0.
 * Notice that the solution set must not contain duplicate triplets.
 */

class ThreeSumSolutions {
public:

    // =========================================================================
    // APPROACH 1: BRUTE FORCE (3 Nested Loops)
    // =========================================================================
    // Logic:
    // - Try every possible triplet (i, j, k) using 3 loops.
    // - If sum == 0, sort the 3 elements and insert into a std::set to handle duplicates.
    //
    // Time Complexity:  O(N^3 * log(M)), where M is the number of unique triplets (set insertion).
    // Space Complexity: O(2 * M) -> O(M) to store unique triplets in the set and result vector.
    // Verdict:          TLE (Time Limit Exceeded) on large inputs.
    vector<vector<int>> threeSumBruteForce(vector<int>& nums) {
        int n = nums.size();
        set<vector<int>> uniqueTriplets; // Automatically removes duplicate triplets

        for (int i = 0; i < n - 2; i++) {
            for (int j = i + 1; j < n - 1; j++) {
                for (int k = j + 1; k < n; k++) {
                    if (nums[i] + nums[j] + nums[k] == 0) {
                        vector<int> temp = {nums[i], nums[j], nums[k]};
                        sort(temp.begin(), temp.end()); // Sort to ensure [-1, 0, 1] == [0, 1, -1]
                        uniqueTriplets.insert(temp);
                    }
                }
            }
        }

        // Convert set to vector<vector<int>>
        vector<vector<int>> ans(uniqueTriplets.begin(), uniqueTriplets.end());
        return ans;
    }


    // =========================================================================
    // APPROACH 2: BETTER (Hashing / 2Sum Reduction)
    // =========================================================================
    // Logic:
    // - Fix the first element nums[i]. Now the problem becomes Two Sum: nums[j] + nums[k] = -nums[i].
    // - Use a hash set (or sorted set) to store elements seen between i and j.
    // - Calculate third = -(nums[i] + nums[j]). If 'third' is in the hash set, we found a triplet.
    // - Insert nums[j] into the hash set as j moves forward (prevents reusing the same index).
    //
    // Time Complexity:  O(N^2 * log(M)) -> N^2 for loops, log(M) for inserting into std::set.
    // Space Complexity: O(N) for the inner hash set + O(M) for the uniqueTriplets set.
    // Verdict:          Better, but extra space and set overhead can still cause TLE on strict judges.
    vector<vector<int>> threeSumBetter(vector<int>& nums) {
        int n = nums.size();
        set<vector<int>> uniqueTriplets;

        for (int i = 0; i < n; i++) {
            set<int> hashSet; // Stores elements between index i and j (reset for every new i)
            
            for (int j = i + 1; j < n; j++) {
                int third = -(nums[i] + nums[j]);

                // Check if the required third element exists in the current window
                if (hashSet.find(third) != hashSet.end()) {
                    vector<int> temp = {nums[i], nums[j], third};
                    sort(temp.begin(), temp.end());
                    uniqueTriplets.insert(temp);
                }
                
                // Add current element to hashSet for future j iterations
                hashSet.insert(nums[j]);
            }
        }

        vector<vector<int>> ans(uniqueTriplets.begin(), uniqueTriplets.end());
        return ans;
    }


    // =========================================================================
    // APPROACH 3: OPTIMAL (Sorting + Two Pointers)
    // =========================================================================
    // Logic:
    // - Sort the array first. This allows us to:
    //   1. Use two pointers (left & right) to find pairs in O(N) time.
    //   2. Skip duplicate elements easily by checking adjacent values (no extra set needed!).
    // - Fix i, set left = i + 1, right = n - 1.
    // - If sum < 0, increment left (need a larger number).
    // - If sum > 0, decrement right (need a smaller number).
    // - If sum == 0, record triplet and skip all duplicate values for left and right.
    //
    // Time Complexity:  O(N log N) for sorting + O(N^2) for nested loop & pointers => O(N^2).
    // Space Complexity: O(1) auxiliary space (ignoring the space required to return the answer).
    // Verdict:          Optimal & Interview Standard.
    vector<vector<int>> threeSumOptimal(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> ans;

        // Step 1: Sort the array
        sort(nums.begin(), nums.end());

        for (int i = 0; i < n; i++) {
            // Optimization: Since array is sorted, if current element > 0, 
            // no three numbers ahead can sum to 0.
            if (nums[i] > 0) break;

            // Skip duplicate values for the first element 'i'
            if (i > 0 && nums[i] == nums[i - 1]) continue;

            // Step 2: Two Pointers initialization
            int left = i + 1;
            int right = n - 1;

            while (left < right) {
                int sum = nums[i] + nums[left] + nums[right];

                if (sum < 0) {
                    left++; // Sum is too small, move left pointer right to increase sum
                } 
                else if (sum > 0) {
                    right--; // Sum is too large, move right pointer left to decrease sum
                } 
                else {
                    // Found a valid triplet
                    ans.push_back({nums[i], nums[left], nums[right]});
                    left++;
                    right--;

                    // Skip duplicate values for 'left' and 'right' pointers
                    while (left < right && nums[left] == nums[left - 1]) left++;
                    while (left < right && nums[right] == nums[right + 1]) right--;
                }
            }
        }

        return ans;
    }
};

// Helper function to print results
void printResult(const string& title, const vector<vector<int>>& res) {
    cout << title << ":\n";
    for (const auto& triplet : res) {
        cout << "  [" << triplet[0] << ", " << triplet[1] << ", " << triplet[2] << "]\n";
    }
    cout << "----------------------------------------\n";
}

int main() {
    vector<int> nums = {-1, 0, 1, 2, -1, -4};
    ThreeSumSolutions solver;

    // Note: Brute Force and Better do not mutate `nums`, Optimal sorts `nums` in-place.
    printResult("1. Brute Force Output", solver.threeSumBruteForce(nums));
    printResult("2. Better (Hashing) Output", solver.threeSumBetter(nums));
    printResult("3. Optimal (Two Pointers) Output", solver.threeSumOptimal(nums));

    return 0;
}