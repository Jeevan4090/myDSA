#include <iostream>
using namespace std;

// Sequence (0-indexed): 0, 1, 1, 2, 3, 5, 8, 13, 21, 34...
int fib(int n) {
    // KEY TAKEAWAYS:
    // 1. Multiple Recursion Calls: Here fib(n-1) finishes its ENTIRE recursion tree
    //    first before fib(n-2) even begins executing.
    // 2. Time Complexity: O(2^N) (exponential) — every call branches into 2 calls,
    //    recomputing the same subproblems repeatedly (e.g., fib(2) is calculated many times).
    //    (For n = 50, ~2^50 operations will cause Time Limit Exceeded; DP optimizes this to O(N).)
    // 3. Space Complexity: O(N) — maximum depth of the recursion call stack at any moment is N
    //    (NOT 2^N, because finished branches pop off the stack before new ones open).
    // 4. Overflow Note: fib(47) exceeds 32-bit signed int; use 'long long' for larger N.

    if (n <= 1) return n;               // Base Case: fib(0) = 0, fib(1) = 1
    return fib(n - 1) + fib(n - 2);     // Multiple recursive calls
}

int main() {
    int n;
    cin >> n;

    int ans = fib(n);
    cout << ans << endl;                // Print result to console
    return 0;                           // Signal normal program exit to OS
}