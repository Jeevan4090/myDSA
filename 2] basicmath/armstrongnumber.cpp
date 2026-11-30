#include <iostream>
#include <cmath> // if using log10
using namespace std;

// Helper for exact integer exponentiation (avoids floating-point pow() bugs)
int intPow(int base, int exp) {
    int res = 1;
    while (exp > 0) {
        res *= base;
        exp--;
    }
    return res;
}

bool isArmstrong(int num) {
    // Definition: A k-digit number equal to the sum of its digits each raised to power k.
    // Examples: 153 = 1^3 + 5^3 + 3^3 | 1634 = 1^4 + 6^4 + 3^4 + 4^4
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(d^2) where d = log10(N) is the number of digits
    //    (O(d) if using a precomputed power or standard 3-digit version).
    // 2. Space Complexity: O(1) — uses constant extra space.
    // 3. General Rule: Raise each digit to 'k' (total digits), NOT always 3.
    //    (Single-digit numbers 0-9 are all Armstrong numbers since d^1 == d.)
    // 4. Negative Numbers: Never Armstrong numbers; return false immediately.

    if (num < 0) return false;
    if (num == 0) return true;

    int dup = num;
    int sum = 0;

    // Step 1: Count total digits (k)
    int k = (int)(log10(num) + 1);

    // Step 2: Sum each digit raised to power k
    while (num > 0) {
        int lastDigit = num % 10;
        sum += intPow(lastDigit, k);
        num /= 10;
    }

    return (sum == dup);
}