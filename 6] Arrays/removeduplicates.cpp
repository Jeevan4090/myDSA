#include <iostream>
#include <vector>
#include <set>
using namespace std;

// ============================================================================
// LEETCODE 26: REMOVE DUPLICATES FROM SORTED ARRAY (IN-PLACE)
// ============================================================================
// Core Idea (Optimal Two-Pointer):
// Maintain two pointers:
// - 'i' (slow pointer): tracks the index of the LAST confirmed unique element.
// - 'j' (fast scanner): scans forward from index 1 to n - 1 looking for the
//   next element strictly different from nums[i].
// Whenever nums[j] != nums[i], advance 'i' by 1 and place nums[j] at nums[i].
// At the end, the first (i + 1) elements hold all unique values in sorted order.
//
// KEY TAKEAWAYS:
// 1. Time Complexity:
//    - Brute Force (std::set): O(N log N + N) time | O(N) auxiliary space.
//    - Optimal (Two-Pointer):  O(N) time | O(1) auxiliary space (in-place).
// 2. Return Value Trap: 'i' is a 0-based index, so the number of unique elements
//    is (i + 1), NOT 'i'.
// 3. Empty Array Edge Case: If nums.empty(), return 0 before accessing nums[0].

// Approach 1: Brute Force (Using std::set) — O(N log N) Time | O(N) Space
int removeDuplicatesBrute(vector<int>& nums) {
    set<int> st;
    for (int x : nums) {
        st.insert(x); // O(log N) per insertion; keeps unique elements sorted
    }

    int idx = 0;
    for (int x : st) {
        nums[idx++] = x;
    }
    return idx;
}

// Approach 2: Optimal (Two-Pointer) — O(N) Time | O(1) Space (LeetCode Solution)
class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        if (nums.empty()) return 0;

        int i = 0; // Index of last confirmed unique element
        for (int j = 1; j < nums.size(); j++) {
            if (nums[j] != nums[i]) {
                i++;
                nums[i] = nums[j];
            }
        }

        return i + 1; // Total count of unique elements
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
    int k = sol.removeDuplicates(nums);

    cout << "Unique count: " << k << "\nArray: ";
    for (int i = 0; i < k; i++) {
        cout << nums[i] << " ";
    }
    cout << endl;
    return 0;
}