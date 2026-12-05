#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <climits>
using namespace std;

/*
 * ============================================================================
 * PROBLEM: Longest Consecutive Sequence (LeetCode 128)
 * GOAL: Given an unsorted array of integers `nums`, return the length of the
 *       longest consecutive elements sequence (e.g., [100,4,200,1,3,2] -> 4).
 *
 * KEY EDGE CASES TO REMEMBER:
 *   1. Empty array: []               -> return 0
 *   2. Duplicates:  [1, 2, 2, 3]     -> return 3 (do NOT reset streak on dupes)
 *   3. Overflow:    [INT_MIN, ...]   -> guard `it - 1` and `x + 1` against UB
 * ============================================================================
 */

class Solution {
private:
    // Helper for Brute Force: O(n) linear scan
    bool linearSearch(const vector<int>& nums, int target) {
        for (int num : nums) {
            if (num == target) return true;
        }
        return false;
    }

public:
    /*
     * ------------------------------------------------------------------------
     * 1. BRUTE FORCE APPROACH
     * ------------------------------------------------------------------------
     * IDEA:
     *   - Treat every element `num` as a potential start of a sequence.
     *   - Keep searching the entire array linearly for `num + 1`, `num + 2`...
     *
     * WHY IT'S SLOW:
     *   - Re-computes sub-sequences repeatedly (e.g., checks 1->2->3->4,
     *     then checks 2->3->4, then 3->4).
     *
     * COMPLEXITY:
     *   - Time : O(n^3) worst-case -> O(n) outer loop * O(n) while * O(n) search
     *   - Space: O(1) auxiliary space
     * ------------------------------------------------------------------------
     */
    int longestConsecutiveBrute(const vector<int>& nums) {
        int longest = 0;

        for (int num : nums) {
            int x = num;
            int cnt = 1;

            // Keep extending the sequence as long as (x + 1) exists in nums
            while (x < INT_MAX && linearSearch(nums, x + 1)) {
                x++;
                cnt++;
            }
            longest = max(longest, cnt);
        }
        return longest;
    }

    /*
     * ------------------------------------------------------------------------
     * 2. BETTER APPROACH (SORTING)
     * ------------------------------------------------------------------------
     * IDEA:
     *   - Sort `nums` so consecutive numbers sit next to each other.
     *   - Walk through once, tracking `prevnum` and `currcnt`:
     *       a) nums[i] == prevnum     -> duplicate, skip without resetting
     *       b) nums[i] - 1 == prevnum -> continues streak, currcnt++
     *       c) otherwise              -> streak broken, reset currcnt = 1
     *
     * TRADEOFF:
     *   - Simple and fast in practice, but mutates input (if passed by ref)
     *     and violates the problem's strict O(n) time requirement.
     *
     * COMPLEXITY:
     *   - Time : O(n log n) due to std::sort + O(n) single pass
     *   - Space: O(1) extra space (O(log n) internal recursion stack for sort)
     * ------------------------------------------------------------------------
     */
    int longestConsecutiveBetter(vector<int> nums) { // passed by value to preserve original
        if (nums.empty()) return 0;

        sort(nums.begin(), nums.end());

        int longest = 1;
        int currcnt = 1;
        int prevnum = nums[0]; // Start at nums[0] to avoid INT_MIN - 1 overflow

        for (int i = 1; i < nums.size(); i++) {
            if (nums[i] == prevnum) {
                continue; // Ignore duplicates; keep current streak alive
            } else if (nums[i] - 1 == prevnum) {
                currcnt++; // Extend consecutive sequence
            } else {
                currcnt = 1; // Gap found; start a new streak
            }
            prevnum = nums[i];
            longest = max(longest, currcnt);
        }
        return longest;
    }

    /*
     * ------------------------------------------------------------------------
     * 3. OPTIMAL APPROACH (HASH SET)
     * ------------------------------------------------------------------------
     * IDEA:
     *   - Insert all elements into an `unordered_set` for O(1) average lookup
     *     and automatic deduplication.
     *   - Iterate over the set. ONLY start counting when `it` is the TRUE
     *     START of a sequence — i.e., `it - 1` is NOT in the set
     *     (`st.find(it - 1) == st.end()`).
     *   - If `it - 1` IS in the set, skip `it` (it will be counted when we
     *     reach the actual start of its chain).
     *
     * WHY TIME COMPLEXITY IS O(n) (NOT O(n^2)):
     *   - Despite the nested `while` loop, each element is visited at most
     *     TWICE: once by the outer `for` loop, and at most once inside the
     *     `while` loop (only triggered by its single sequence starter).
     *
     * COMPLEXITY:
     *   - Time : O(n) average (O(n) insertion + O(2n) traversal)
     *   - Space: O(n) to store elements in the unordered_set
     * ------------------------------------------------------------------------
     */
    int longestConsecutiveOptimal(const vector<int>& nums) {
        if (nums.empty()) return 0;

        unordered_set<int> st(nums.begin(), nums.end());
        int longest = 1;

        for (int it : st) {
            // Check if `it` has no predecessor -> `it` starts a sequence
            if (it == INT_MIN || st.find(it - 1) == st.end()) {
                int cnt = 1;
                int x = it;

                // Count forward: x+1, x+2, ...
                while (x < INT_MAX && st.find(x + 1) != st.end()) {
                    x++;
                    cnt++;
                }
                longest = max(longest, cnt);
            }
        }
        return longest;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {100, 4, 200, 1, 3, 2, 2}; // Expected: 4 ([1, 2, 3, 4])

    cout << "Brute Force : " << sol.longestConsecutiveBrute(nums) << "\n";
    cout << "Better      : " << sol.longestConsecutiveBetter(nums) << "\n";
    cout << "Optimal     : " << sol.longestConsecutiveOptimal(nums) << "\n";

    return 0;
}