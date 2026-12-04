#include <iostream>
#include <vector>
#include <algorithm> // for sort, reverse, swap, next_permutation
using namespace std;

// ============================================================================
// LEETCODE 31: NEXT PERMUTATION — BRUTE FORCE vs. OPTIMAL
// ============================================================================
// Problem: Rearrange 'nums' into its lexicographically next greater permutation.
// If no greater permutation exists (descending order), rearrange to the lowest
// possible order (sorted ascending). Must be in-place with O(1) extra memory.
// Example: [2, 1, 5, 4, 3, 0, 0]  ->  [2, 3, 0, 0, 1, 4, 5]
//
// KEY TAKEAWAYS:
// 1. Approach Comparison:
//    - Brute Force (Generate & Sort): O(N! * N) Time | O(N! * N) Space -> TLE for N >= 10!
//    - STL Built-in:                  O(N) Time      | O(1) Space
//    - Optimal (3-Step In-Place):     O(3N) = O(N)   | O(1) Space (Interview Standard)
// 2. Two Classic Bugs to Avoid in Optimal:
//    - Always 'return;' immediately inside 'if (idx == -1)' after reversing,
//      otherwise 'nums[idx]' accesses nums[-1] and crashes!
//    - Always wrap 'swap(nums[i], nums[idx]); break;' in curly braces { }.
// 3. Duplicate Trap: Use strict '<' (nums[i] < nums[i + 1]) and strict '>'
//    (nums[i] > nums[idx]) so equal elements don't trigger unnecessary swaps.

// ============================================================================
// APPROACH 1: BRUTE FORCE (Generate All Permutations, Sort, Find Next)
// Time: O(N! * N) | Space: O(N! * N) — Conceptual / Small N Only
// ============================================================================
void generatePermutations(int idx, vector<int>& arr, vector<vector<int>>& allPerms) {
    if (idx == arr.size()) {
        allPerms.push_back(arr);
        return;
    }
    for (int i = idx; i < arr.size(); i++) {
        swap(arr[idx], arr[i]);
        generatePermutations(idx + 1, arr, allPerms);
        swap(arr[idx], arr[i]); // Backtrack
    }
}

void nextPermutationBrute(vector<int>& nums) {
    vector<int> sortedCopy = nums;
    sort(sortedCopy.begin(), sortedCopy.end()); // Start from smallest permutation

    // Generate all N! permutations
    vector<vector<int>> allPerms;
    generatePermutations(0, sortedCopy, allPerms);

    // Sort and remove duplicate permutations (needed if 'nums' has duplicates)
    sort(allPerms.begin(), allPerms.end());
    allPerms.erase(unique(allPerms.begin(), allPerms.end()), allPerms.end());

    // Locate current 'nums' and pick the next one (wrap around to 0 if at the end)
    for (int i = 0; i < allPerms.size(); i++) {
        if (allPerms[i] == nums) {
            nums = allPerms[(i + 1) % allPerms.size()];
            return;
        }
    }
}

// ============================================================================
// APPROACH 2: OPTIMAL (3-Step Breakpoint + Swap + Reverse — In-Place)
// Time: O(3N) = O(N) | Space: O(1)
// ============================================================================
class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int n = nums.size();
        int idx = -1;

        // Step 1: Find the rightmost dip (breakpoint) where nums[i] < nums[i + 1]
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] < nums[i + 1]) {
                idx = i;
                break;
            }
        }

        // Edge Case: Array is entirely descending (largest permutation) -> wrap to smallest
        if (idx == -1) {
            reverse(nums.begin(), nums.end());
            return;
        }

        // Step 2: Find the smallest element > nums[idx] on the right and swap
        for (int i = n - 1; i > idx; i--) {
            if (nums[i] > nums[idx]) {
                swap(nums[i], nums[idx]);
                break;
            }
        }

        // Step 3: Reverse the descending suffix [idx + 1 ... n - 1] to ascending
        reverse(nums.begin() + idx + 1, nums.end());

        // Note: STL built-in equivalent for Steps 1–3:
        // next_permutation(nums.begin(), nums.end());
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
    sol.nextPermutation(nums); // Calls Optimal O(N) Approach

    for (int x : nums) {
        cout << x << " ";
    }
    cout << endl;
    return 0;
}