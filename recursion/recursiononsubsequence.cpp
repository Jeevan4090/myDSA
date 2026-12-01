#include <iostream>
#include <vector>
using namespace std;

// Definition: A subsequence is a contiguous or non-contiguous sequence that
// maintains the relative order of elements from the original array.
// (An array of size N has 2^N total subsequences, including the empty one.)

void printSubsequences(int i, vector<int>& ans, const vector<int>& arr, int n) {
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(2^N * N) — 2^N recursive leaf calls (pick or not pick for
    //    each element), and printing each subsequence takes up to O(N) time.
    // 2. Space Complexity: O(N) — maximum recursion stack depth is N + O(N) for 'ans'
    //    (ONLY when 'ans' is passed by reference '&'; passing by value takes O(N^2)).
    // 3. Base Case Trap: Always use (i == n), NOT (i > n), so arr[n] is never accessed.
    // 4. Backtracking Rule: Everything pushed before the "Pick" recursive call MUST be
    //    popped (ans.pop_back()) before making the "Not Pick" recursive call.

    // Base Case: considered all elements from index 0 to n - 1
    if (i == n) {
        if (ans.empty()) {
            cout << "{}";
        } else {
            for (int x : ans) cout << x << " ";
        }
        cout << endl;
        return;
    }

    // Choice 1: PICK arr[i]
    ans.push_back(arr[i]);
    printSubsequences(i + 1, ans, arr, n);

    // Backtrack: undo the pick before exploring the "Not Pick" branch
    ans.pop_back();

    // Choice 2: NOT PICK arr[i]
    printSubsequences(i + 1, ans, arr, n);
}

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    vector<int> ans;
    printSubsequences(0, ans, arr, n);
    return 0;
}