#include <iostream>
using namespace std;

bool isPalindrome(int n) {
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(log10(N)) — loops once per digit (dividing by 10 each step).
    // 2. Space Complexity: O(1) — uses constant extra space.
    // 3. Duplicate Copy Trap: Always save a copy of 'n' (dup = n) BEFORE the while loop,
    //    because 'n' is reduced to 0 by the end of the loop.
    // 4. Negative Numbers: Never palindromes due to the '-' sign (e.g., -121 reversed is 121-).
    // 5. Overflow Guard: Use 'long long' for revNum so reversing large 32-bit ints
    //    (like 2147483647) doesn't cause signed integer overflow on LeetCode.

    if (n < 0) return false; // Negative numbers are not palindromes

    int dup = n;             // Store original number for comparison
    long long revNum = 0;    // 'long long' prevents 32-bit int overflow during reversal

    while (n > 0) {
        int lastDigit = n % 10;
        revNum = (revNum * 10) + lastDigit;
        n /= 10;
    }

    return (revNum == dup);  // True for 121 and 0; false for 10 or 123
}