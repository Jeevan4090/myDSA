#include <iostream>
#include <vector>
#include <algorithm> // for swap
using namespace std;

// ============================================================================
// LEETCODE 283: MOVE ZEROES TO THE END (IN-PLACE, PRESERVING RELATIVE ORDER)
// ============================================================================
// Example: nums = [0, 1, 0, 3, 12]  ->  [1, 3, 12, 0, 0]
//
// KEY TAKEAWAYS:
// 1. Time Complexity:
//    - Brute Force (Temp Vector): O(2N) = O(N) time | O(N) auxiliary space.
//    - Optimal (Two-Pointer):     O(N) time        | O(1) auxiliary space (in-place).
// 2. Relative Order Constraint: Non-zero elements MUST stay in their original
//    relative order (that's why you cannot just swap from both ends like reverse).
// 3. Out-of-Bounds Guard Trap: Always check 'j < n' BEFORE 'nums[j] != 0' so an
//    array with zero '0's (e.g., [1, 2, 3]) doesn't read past nums.size().

// Approach 1: Brute Force (Temporary Vector) — O(2N) Time | O(N) Space
void moveZeroesBrute(vector<int>& nums) {
    int n = nums.size();
    vector<int> temp;

    // 1. Collect all non-zero elements in order
    for (int i = 0; i < n; i++) {
        if (nums[i] != 0) {
            temp.push_back(nums[i]);
        }
    }

    // 2. Copy non-zero elements back to the front of nums
    int nz = temp.size();
    for (int i = 0; i < nz; i++) {
        nums[i] = temp[i];
    }

    // 3. Fill the remaining positions with 0
    for (int i = nz; i < n; i++) {
        nums[i] = 0;
    }
}

// Approach 2: Optimal (Two-Pointer Swap) — O(N) Time | O(1) Space (LeetCode Best)
class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int n = nums.size();

        // Step 1: Find the index 'j' of the FIRST zero in the array
        int j = 0;
        while (j < n && nums[j] != 0) { // 'j < n' guard prevents out-of-bounds if no 0 exists
            j++;
        }

        // If no zero was found (j == n), the array is already valid
        if (j == n) return;

        // Step 2: Scan from (j + 1) to (n - 1); swap every non-zero with nums[j]
        for (int i = j + 1; i < n; i++) { // Fixed: 'i < n' (not 'j < n')
            if (nums[i] != 0) {
                swap(nums[i], nums[j]);
                j++; // Advance 'j' to the next zero position
            }
        }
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
    sol.moveZeroes(nums);

    for (int x : nums) {
        cout << x << " ";
    }
    cout << endl;
    return 0;
}