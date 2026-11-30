#include <iostream>
#include <climits> // for INT_MAX, INT_MIN
using namespace std;

// Approach 1: Standard DSA Approach (Positive Numbers)
int reverseNumber(int num) {
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(log10(N)) — loops once per digit (dividing by 10 each step).
    // 2. Space Complexity: O(1) — no extra memory or math functions (pow/log10) needed.
    // 3. Trailing zeros drop automatically: reversing 10400 produces 401.

    int revNum = 0; // Always initialize to 0!
    while (num > 0) {
        int lastDigit = num % 10;          // Extract last digit
        revNum = (revNum * 10) + lastDigit;// Shift existing digits left and append
        num /= 10;                         // Remove last digit
    }
    return revNum;
}

// Approach 2: LeetCode Safe Version (Handles Negatives + 32-bit Overflow)
int reverseLeetCode(int num) {
    // KEY TAKEAWAYS:
    // 1. Using while (num != 0) handles negative numbers automatically in C++
    //    because (-123 % 10) gives -3 and (-123 / 10) gives -12.
    // 2. Overflow Guard: Reversing a valid 32-bit int like 1534236469 exceeds INT_MAX
    //    (2,147,483,647). Check BEFORE multiplying by 10 to avoid Undefined Behavior.

    int revNum = 0;
    while (num != 0) {
        int lastDigit = num % 10;

        // Check if revNum * 10 + lastDigit will overflow 32-bit signed int
        if (revNum > INT_MAX / 10 || (revNum == INT_MAX / 10 && lastDigit > 7)) return 0;
        if (revNum < INT_MIN / 10 || (revNum == INT_MIN / 10 && lastDigit < -8)) return 0;

        revNum = (revNum * 10) + lastDigit;
        num /= 10;
    }
    return revNum;
}