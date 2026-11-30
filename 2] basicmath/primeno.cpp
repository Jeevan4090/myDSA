#include <iostream>
using namespace std;

// Approach 1: Brute Force — O(N)
bool isPrimeBrute(int n) {
    // A prime number is greater than 1 and has ONLY two divisors: 1 and itself.
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(N) — counts divisors from 1 to N.
    // 2. Space Complexity: O(1) — uses constant extra space.
    // 3. Edge Cases: 0, 1, and all negative numbers are NOT prime.

    if (n <= 1) return false;

    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        if (n % i == 0) {
            cnt++;
        }
    }
    return (cnt == 2);
}

// Approach 2: Optimal (Square Root Check) — O(sqrt(N))
bool isPrimeOptimal(int n) {
    // If a number N has any factor > sqrt(N), it must have a paired factor < sqrt(N).
    // So if we find NO divisors in [2, sqrt(N)], N is prime.
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(sqrt(N)) — worst case (when N is prime) runs up to sqrt(N).
    // 2. Space Complexity: O(1) — uses constant extra space.
    // 3. Early Exit: Returning 'false' on the very first divisor makes composite checks
    //    even faster in practice.
    // 4. Loop Condition Tip: Use (1LL * i * i <= n) instead of (i * i <= n) or
    //    (i <= sqrt(n)) to prevent signed int overflow near INT_MAX.

    if (n <= 1) return false;

    for (int i = 2; 1LL * i * i <= n; i++) {
        if (n % i == 0) {
            return false; // Found a divisor other than 1 and n -> not prime
        }
    }
    return true;
}