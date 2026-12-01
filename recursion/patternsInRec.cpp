#include <iostream>
#include <vector>
using namespace std;

void print(int arr[], int n, int i, vector<int>& ans, int sum) {
    if (i == n) {
        if (sum == 10) {
            for (int x : ans) cout << x << " ";
            cout << endl;
        }
        return; // Must be outside 'if (sum == 10)' so ALL base cases stop here
    }

    // Pick arr[i]
    ans.push_back(arr[i]);
    sum += arr[i];
    print(arr, n, i + 1, ans, sum); // Pass (i + 1) instead of mutating i++

    // Backtrack
    ans.pop_back();
    sum -= arr[i]; // Now subtracts the exact same arr[i] that was added

    // Not Pick arr[i]
    print(arr, n, i + 1, ans, sum);
}

int main() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    vector<int> ans;
    print(arr.data(), n, 0, ans, 0);
    return 0;
}
//trcick to print only 1 : in base case if cnd return else eturn false , then add recursive calls of pick and not pick in if 

// #include <iostream>
// #include <vector>
// using namespace std;

// bool printOneSubsequence(int i, vector<int>& ans, int sum, int target, const vector<int>& arr, int n) {
//     // KEY TAKEAWAYS:
//     // 1. Time Complexity: O(2^N * N) worst case (if no subsequence sums to target),
//     //    but exits early in practice the instant the first match is found.
//     // 2. Space Complexity: O(N) — auxiliary recursion stack + 'ans' vector.
//     // 3. Why plain 'return;' fails: In a void function, 'return;' only exits the current
//     //    stack frame; parent calls still resume and explore remaining branches.
//     // 4. The Bool Short-Circuit Pattern: Return 'true' when a match is found, and wrap
//     //    each recursive call in 'if (func(...) == true) return true;' to unwind immediately
//     //    without making any further recursive calls.

//     // Base Case: reached the end of the array
//     if (i == n) {
//         if (sum == target) {
//             for (int x : ans) cout << x << " ";
//             cout << endl;
//             return true;  // Signal to all parent calls: "Found one! Stop searching."
//         }
//         return false;     // Signal to parent: "Not found on this path, keep looking."
//     }

//     // Choice 1: PICK arr[i]
//     ans.push_back(arr[i]);
//     sum += arr[i];
//     if (printOneSubsequence(i + 1, ans, sum, target, arr, n) == true) {
//         return true;      // Immediately unwinds — skips backtracking and Choice 2!
//     }

//     // Backtrack (only runs if Choice 1 returned false)
//     ans.pop_back();
//     sum -= arr[i];

//     // Choice 2: NOT PICK arr[i]
//     if (printOneSubsequence(i + 1, ans, sum, target, arr, n) == true) {
//         return true;      // Immediately unwinds
//     }

//     return false;         // Neither branch found a valid subsequence
// }

// int main() {
//     int n, k;
//     cin >> n >> k;

//     vector<int> arr(n);
//     for (int i = 0; i < n; i++) {
//         cin >> arr[i];
//     }

//     vector<int> ans;
//     if (!printOneSubsequence(0, ans, 0, k, arr, n)) {
//         cout << "No subsequence found" << endl;
//     }
//     return 0;
// }

// to count : // 3. The Count Pattern: Return 1 when the base case condition holds, 0 otherwise,
    //    and simply return (leftBranch + rightBranch).
    // 4. Positive-Only Pruning: If all elements in arr are > 0, you can add
    //    'if (sum > target) return 0;' at the top to stop early.
//     #include <iostream>
// #include <vector>
// using namespace std;

// // Approach 1: Functional Recursion (Cleanest & DP-Ready)
// int countSubsequences(int i, int sum, int target, const vector<int>& arr, int n) {
//     // KEY TAKEAWAYS:
//     // 1. Time Complexity: O(2^N) — explores all 2^N pick/not-pick states (faster than
//     //    printing because there is no O(N) loop to print a vector at the leaves).
//     // 2. Space Complexity: O(N) — auxiliary recursion stack depth is N (no vector needed!).
//     // 3. The Count Pattern: Return 1 when the base case condition holds, 0 otherwise,
//     //    and simply return (leftBranch + rightBranch).
//     // 4. Positive-Only Pruning: If all elements in arr are > 0, you can add
//     //    'if (sum > target) return 0;' at the top to stop early.

//     // Base Case: reached the end of the array
//     if (i == n) {
//         if (sum == target) return 1; // Valid subsequence found -> contributes 1 to count
//         return 0;                    // Otherwise contributes 0
//     }

//     // Choice 1: PICK arr[i]
//     sum += arr[i];
//     int left = countSubsequences(i + 1, sum, target, arr, n);

//     // Backtrack
//     sum -= arr[i];

//     // Choice 2: NOT PICK arr[i]
//     int right = countSubsequences(i + 1, sum, target, arr, n);

//     return left + right;
// }

// // Approach 2: Parameterized Counter (Incrementing 'cnt' when sum == 10)
// void countWithParam(int i, int sum, int target, const vector<int>& arr, int n, int& cnt) {
//     if (i == n) {
//         if (sum == target) {
//             cnt++; // Increment counter directly when sum == 10
//         }
//         return;
//     }

//     // Pick
//     countWithParam(i + 1, sum + arr[i], target, arr, n, cnt);
//     // Not Pick
//     countWithParam(i + 1, sum, target, arr, n, cnt);
// }

// int main() {
//     int n;
//     cin >> n;

//     vector<int> arr(n);
//     for (int i = 0; i < n; i++) {
//         cin >> arr[i];
//     }

//     int target = 10;

//     // Using Functional Recursion (Approach 1)
//     cout << countSubsequences(0, 0, target, arr, n) << endl;

//     // Using Parameterized Counter (Approach 2)
//     int cnt = 0;
//     countWithParam(0, 0, target, arr, n, cnt);
//     cout << cnt << endl;

//     return 0;
// }