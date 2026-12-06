#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

/*
 * Problem: Majority Element II (LeetCode 229)
 * Given an integer array of size n, find all elements that appear more than ⌊ n/3 ⌋ times.
 * 
 * Key Mathematical Observation:
 * There can be AT MOST 2 elements in an array that appear strictly more than ⌊ n/3 ⌋ times.
 * (Proof: If there were 3 such elements, their total count would be at least 3 * (n/3 + 1) = n + 3 > n, which is impossible.)
 */

class MajorityElementNBy3 {
public:

    // =========================================================================
    // APPROACH 1: Brute Force (Nested Loops)
    // =========================================================================
    // Logic: For every element, count its occurrences in the entire array.
    //        Add to result if count > n/3 and it's not already added.
    // Time Complexity:  O(N^2) -> Nested loop checking every element.
    // Space Complexity: O(1)   -> Ignoring the output vector (which holds max 2 elements).
    vector<int> bruteForce(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans;

        for (int i = 0; i < n; i++) {
            // Optimization: If ans already has 2 elements, we can stop early
            if (ans.size() == 2) break;

            // Skip if nums[i] is already recorded in ans
            if (ans.empty() || ans[0] != nums[i]) {
                int count = 0;
                for (int j = 0; j < n; j++) {
                    if (nums[j] == nums[i]) {
                        count++;
                    }
                }
                if (count > n / 3) {
                    ans.push_back(nums[i]);
                }
            }
        }
        return ans;
    }

    // =========================================================================
    // APPROACH 2: Better Approach (Hashing / Frequency Map)
    // =========================================================================
    // Logic: Store frequency of each element in an unordered_map.
    //        The exact moment an element's frequency hits (n/3) + 1, add it to ans.
    //        (Checking == (n/3) + 1 avoids adding duplicates without needing a second pass).
    // Time Complexity:  O(N) average (O(N^2) worst-case due to hash collisions), 
    //                   or O(N log N) if using std::map.
    // Space Complexity: O(N) to store frequencies in the hash map.
    vector<int> betterHashing(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans;
        unordered_map<int, int> freq;
        int threshold = (n / 3) + 1; // Minimum occurrences needed

        for (int num : nums) {
            freq[num]++;

            // Add only at the exact threshold so we don't push duplicates
            if (freq[num] == threshold) {
                ans.push_back(num);
            }

            // Maximum 2 majority elements can exist
            if (ans.size() == 2) break;
        }
        return ans;
    }

    // =========================================================================
    // APPROACH 3: Optimal Approach (Extended Boyer-Moore Voting Algorithm)
    // =========================================================================
    // Logic: 
    //   1. Maintain two candidates (el1, el2) and their counts (cnt1, cnt2).
    //   2. Cancel out triplets of distinct elements. Any element appearing > n/3 
    //      times is guaranteed to survive as one of the two candidates.
    //   3. Verification Pass: Boyer-Moore only gives *potential* candidates 
    //      (e.g., for [1, 2, 3], 1 and 2 survive, though neither appears > 3/3 times).
    //      So we MUST manually count their actual frequencies in a second loop.
    // Time Complexity:  O(N) + O(N) = O(2N) -> Linear time.
    // Space Complexity: O(1) -> Only 4 integer variables used.
    vector<int> optimalBoyerMoore(vector<int>& nums) {
        int n = nums.size();
        int cnt1 = 0, cnt2 = 0;
        int el1 = INT_MIN, el2 = INT_MIN; // Initialize with a dummy value

        // Step 1: Find potential candidates
        for (int i = 0; i < n; i++) {
            // Note: Check (nums[i] != el2) before assigning el1 to ensure 
            // el1 and el2 never hold the same element!
            if (cnt1 == 0 && nums[i] != el2) {
                cnt1 = 1;
                el1 = nums[i];
            } 
            else if (cnt2 == 0 && nums[i] != el1) {
                cnt2 = 1;
                el2 = nums[i];
            } 
            else if (nums[i] == el1) {
                cnt1++;
            } 
            else if (nums[i] == el2) {
                cnt2++;
            } 
            else {
                // Current element matches neither candidate -> cancel out a triplet
                cnt1--;
                cnt2--;
            }
        }

        // Step 2: Manually verify if the candidates actually appear > n/3 times
        cnt1 = 0;
        cnt2 = 0;
        for (int num : nums) {
            if (num == el1) cnt1++;
            else if (num == el2) cnt2++; // 'else if' handles edge cases where el1 == el2 == INT_MIN
        }

        vector<int> ans;
        int threshold = (n / 3) + 1;
        if (cnt1 >= threshold) ans.push_back(el1);
        if (cnt2 >= threshold) ans.push_back(el2);

        // Optional: sort(ans.begin(), ans.end()); if sorted output is required
        return ans;
    }
};

// Helper function to print results
void printVector(const string& label, const vector<int>& vec) {
    cout << label << ": [ ";
    for (int x : vec) cout << x << " ";
    cout << "]\n";
}

int main() {
    MajorityElementNBy3 solver;
    vector<int> nums = {1, 1, 1, 3, 3, 2, 2, 2}; // n = 8, n/3 = 2 -> need > 2 (at least 3)

    printVector("1. Brute Force  ", solver.bruteForce(nums));
    printVector("2. Better (Hash)", solver.betterHashing(nums));
    printVector("3. Optimal (BM) ", solver.optimalBoyerMoore(nums));

    return 0;
}