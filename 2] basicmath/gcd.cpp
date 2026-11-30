#include <iostream>
#include <algorithm> // for min, __gcd (GCC/Clang)
#include <numeric>   // for std::gcd (C++17 standard)
using namespace std;

// Approach 1: Brute Force — O(min(a, b))
int gcdBrute(int a, int b) {
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(min(a, b)) — the largest possible divisor of two numbers
    //    cannot exceed the smaller of the two.
    // 2. Space Complexity: O(1) — uses constant extra space.
    // 3. Iterating backwards from min(a, b) down to 1 lets us return on the FIRST common divisor.

    int limit = min(a, b);
    for (int i = limit; i >= 1; i--) {
        if (a % i == 0 && b % i == 0) {
            return i;
        }
    }
    return 1;
}

// Approach 2: Euclidean Algorithm (Modulo / Subtraction) — O(log(min(a, b)))
int gcdEuclidean(int a, int b) {
    // Core Identity: gcd(a, b) == gcd(a % b, b) until one becomes 0;
    // the non-zero number remaining is the GCD.
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(log(min(a, b))) — repeated modulo shrinks the numbers
    //    exponentially fast (much faster than repeated subtraction gcd(a - b, b)).
    // 2. Space Complexity: O(1) iterative (O(log(min(a, b))) recursion stack if recursive).
    // 3. Zero Handling: gcd(x, 0) == x and gcd(0, y) == y.

    while (a > 0 && b > 0) {
        if (a > b) a = a % b;
        else       b = b % a;
    }
    return (a == 0) ? b : a;
}

// Approach 3: Built-in & LCM Relation
// void explainGcdAndLcm() {
//     // KEY TAKEAWAYS:
//     // 1. Standard C++17+: use std::gcd(a, b) from <numeric> (handles negatives & zeros cleanly).
//     //    (Avoid __gcd — it's a non-standard GCC/Clang extension.)
//     // 2. LCM Formula: lcm(a, b) = (a * b) / gcd(a, b).
//     //    Always divide BEFORE multiplying: (a / gcd(a, b)) * b (using 1LL) to avoid overflow.

//     int a = 20, b = 28;
//     int g = gcd(a, b);                    // 4 (C++17 std::gcd)
//     long long lcm = (1LL * a / g) * b;    // (20 / 4) * 28 = 140

//     cout << "GCD: " << g << ", LCM: " << lcm << endl;
// }