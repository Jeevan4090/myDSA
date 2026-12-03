#include <iostream>
#include <vector>
using namespace std;

// ============================================================================
// LEETCODE 268: MISSING NUMBER — ALL APPROACHES
// ============================================================================
// Problem: Given an array 'nums' containing 'n' distinct numbers in the range
// [0, n], return the only number in the range that is missing from the array.
// Example: nums = [3, 0, 1] (n = 3, range [0, 3]) -> Missing = 2
//
// KEY TAKEAWAYS:
// 1. Approach Comparison:
//    - Approach 1 (Brute Force - Linear Search): O(N^2) Time | O(1) Space
//    - Approach 2 (Better - Frequency Hashing):  O(2N) Time  | O(N) Space
//    - Approach 3A (Optimal - Math Sum):         O(N) Time   | O(1) Space
//    - Approach 3B (Optimal - Bitwise XOR):      O(N) Time   | O(1) Space (Best!)
// 2. Integer Overflow Trap (Math Sum vs XOR):
//    - If N = 10^5, N * (N + 1) / 2 = 5 * 10^9, which OVERFLOWS a 32-bit 'int'
//      (INT_MAX is ~2.14 * 10^9)! Always cast to 'long long' for the sum formula.
//    - Bitwise XOR NEVER overflows because XOR only flips bits within the existing
//      bit-width, making XOR strictly superior to the sum formula for huge N!
// 3. Core XOR Properties Used:
//    - a ^ a = 0  (identical numbers cancel out)
//    - a ^ 0 = a  (XOR with 0 leaves the number unchanged)
//    - Commutative & Associative: order of XOR operations doesn't matter.

// ============================================================================
// APPROACH 1: BRUTE FORCE (Check every number from 0 to N via linear scan)
// Time: O(N^2) | Space: O(1)
// ============================================================================
int missingNumberBrute(const vector<int>& nums) {
    int n = nums.size();

    // Check each candidate number 'num' in [0 ... n]
    for (int num = 0; num <= n; num++) {
        bool found = false;
        for (int i = 0; i < n; i++) {
            if (nums[i] == num) {
                found = true;
                break;
            }
        }
        if (!found) return num;
    }
    return -1;
}

// ============================================================================
// APPROACH 2: BETTER (Frequency Hash Array)
// Time: O(2N) = O(N) | Space: O(N + 1) = O(N)
// ============================================================================
int missingNumberBetter(const vector<int>& nums) {
    int n = nums.size();
    vector<int> hash(n + 1, 0); // Indices 0 to n initialized to 0

    // Mark every present number
    for (int i = 0; i < n; i++) {
        hash[nums[i]] = 1;
    }

    // Find the unmarked index in [0 ... n]
    for (int num = 0; num <= n; num++) {
        if (hash[num] == 0) {
            return num;
        }
    }
    return -1;
}

// ============================================================================
// APPROACH 3A: OPTIMAL (Math Sum Formula)
// Time: O(N) | Space: O(1)
// ============================================================================
int missingNumberOptimalSum(const vector<int>& nums) {
    long long n = nums.size();
    long long expectedSum = n * (n + 1) / 2; // Cast to long long to avoid overflow!

    long long actualSum = 0;
    for (int x : nums) {
        actualSum += x;
    }

    return static_cast<int>(expectedSum - actualSum);
}

// ============================================================================
// APPROACH 3B: OPTIMAL (Bitwise XOR — Single Pass, Zero Overflow Risk)
// Time: O(N) | Space: O(1)
// ============================================================================
class Solution {
public:
    int missingNumber(vector<int>& nums) {
        int n = nums.size();
        int xorAll = 0;

        // XOR all indices [0 ... n-1] and all elements nums[0 ... n-1] in ONE loop
        for (int i = 0; i < n; i++) {
            xorAll ^= i;
            xorAll ^= nums[i];
        }

        // Include 'n' (the final number in range [0, n])
        xorAll ^= n;

        // Every present number appears twice (once as index/n, once in nums) -> cancels to 0.
        // Only the missing number appears once -> survives!
        return xorAll;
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
    cout << "Optimal (XOR):   " << sol.missingNumber(nums) << endl;
    cout << "Optimal (Sum):   " << missingNumberOptimalSum(nums) << endl;
    cout << "Better (Hash):   " << missingNumberBetter(nums) << endl;
    cout << "Brute (Search):  " << missingNumberBrute(nums) << endl;

    return 0;
}