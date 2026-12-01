#include <iostream>
#include <string>
using namespace std;

bool isPalindrome(const string& s, int i) {
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(N/2) -> O(N) — checks half the string, doing O(1) work per call.
    // 2. Space Complexity: O(N/2) -> O(N) — auxiliary call stack space for N/2 frames.
    // 3. Pass by Const Reference (const string& s): Prevents copying the whole string
    //    on every recursive call (which would otherwise degrade space/time to O(N^2)).
    // 4. Return Recursive Call Trap: Always write 'return isPalindrome(s, i + 1);'.
    //    Forgetting 'return' discards a 'false' from deeper calls and always returns 'true'.

    int n = s.length();

    if (i >= n / 2) return true;              // Base Case: crossed the middle with all matches
    if (s[i] != s[n - 1 - i]) return false;   // Mismatch found -> exit immediately

    return isPalindrome(s, i + 1);            // Propagate the deeper call's result upward
}

int main() {
    string s;
    cin >> s;

    // Prints "true" or "false" instead of 1 or 0 using boolalpha
    cout << boolalpha << isPalindrome(s, 0) << endl;
    return 0;
}