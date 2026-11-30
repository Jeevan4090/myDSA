#include <iostream>
#include <cmath> // for log10, abs
using namespace std;

// Approach 1: Iterative Division (Safest & Most Reliable)
int countDigits(int n) {
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(log10(N)) — whenever a loop divides N by 10 on every step,
    //    the iterations equal the base-10 logarithm of N (i.e., total digits).
    // 2. Space Complexity: O(1) — uses constant extra space.
    // 3. Edge Case (n == 0): A plain while(n > 0) loop returns 0 instead of 1 for n = 0!
    //    Always handle n == 0 explicitly.

    if (n == 0) return 1;
    n = abs(n); // Handles negative inputs safely

    int count = 0; // Fixed missing semicolon from your snippet
    while (n > 0) {
        count++;
        n /= 10;
    }
    return count;
}

// Approach 2: Logarithmic Formula
int countDigitsOptimal(int n) {
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(1) — computed in a single step.
    // 2. Edge Case Trap: log10(0) is undefined (-inf) and log10(negative) is NaN,
    //    so always guard against n == 0 and take abs(n).
    // 3. Precision Note: For very large numbers (~10^18), floating-point precision in
    //    log10 can occasionally be off by 1; Approach 1 is safer in interviews.

    if (n == 0) return 1;
    return (int)(log10(abs(n)) + 1);
}