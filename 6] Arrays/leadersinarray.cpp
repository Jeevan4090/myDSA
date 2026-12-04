#include <iostream>
#include <vector>
#include <algorithm> // for reverse, max
#include <climits>   // for INT_MIN
using namespace std;

// ============================================================================
// LEADERS IN AN ARRAY — BRUTE FORCE vs. OPTIMAL
// ============================================================================
// Problem: An element is a "Leader" if it is strictly greater than all elements
// to its right. The rightmost element is always a leader. Return all leaders
// in their original left-to-right order.
// Example: nums = [10, 22, 12, 3, 0, 6]  ->  [22, 12, 6]
//
// KEY TAKEAWAYS:
// 1. Time Complexity:
//    - Brute Force (Nested Loop): O(N^2) Time | O(1) auxiliary space.
//    - Optimal (Suffix Max Scan): O(N) Time   | O(1) auxiliary space (+ O(N) output).
// 2. Reverse Order Trap: Scanning from right-to-left collects leaders in reverse
//    order ([6, 12, 22]). Call 'reverse(ans.begin(), ans.end())' to restore
//    original left-to-right order ([22, 12, 6]) — adds O(N) time, still O(N) total!
// 3. Strict vs. Non-Strict Trap:
//    - Strictly greater (Striver):       if (nums[i] > mx)
//    - Greater or equal (GeeksforGeeks): if (nums[i] >= mx)

// ============================================================================
// APPROACH 1: BRUTE FORCE (Check every element to its right)
// Time: O(N^2) | Space: O(1) auxiliary
// ============================================================================
vector<int> leadersBrute(const vector<int>& nums) {
    int n = nums.size();
    vector<int> ans;

    for (int i = 0; i < n; i++) {
        bool isLeader = true;
        for (int j = i + 1; j < n; j++) {
            if (nums[j] >= nums[i]) { // Change to '>' if equal elements are allowed
                isLeader = false;
                break;
            }
        }
        if (isLeader) {
            ans.push_back(nums[i]);
        }
    }

    return ans;
}

// ============================================================================
// APPROACH 2: OPTIMAL (Right-to-Left Running Suffix Maximum)
// Time: O(2N) = O(N) | Space: O(1) auxiliary
// ============================================================================
class Solution {
public:
    vector<int> leaders(vector<int>& nums) {
        int n = nums.size();
        int mx = INT_MIN;
        vector<int> ans;

        // Scan from right to left; any element > max seen so far is a leader
        for (int i = n - 1; i >= 0; i--) {
            if (nums[i] > mx) { // Use '>=' if platform defines leader as >= right elements
                ans.push_back(nums[i]);
                mx = nums[i];
            }
        }

        // Restore original left-to-right appearance order
        reverse(ans.begin(), ans.end());
        return ans;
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
    vector<int> res = sol.leaders(nums);

    for (int x : res) {
        cout << x << " ";
    }
    cout << endl;
    return 0;
}