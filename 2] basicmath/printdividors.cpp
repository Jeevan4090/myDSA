#include <iostream>
#include <vector>
#include <algorithm> // for sort
using namespace std;

// Approach 1: Brute Force — O(N)
void printDivisorsBrute(int n) {
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(N) — checks every number from 1 to N.
    // 2. Space Complexity: O(1) — prints directly in ascending order.

    for (int i = 1; i <= n; i++) {
        if (n % i == 0) {
            cout << i << " ";
        }
    }
    cout << endl;
}

// Approach 2: Optimal (Paired Factors) — O(sqrt(N))
void printDivisorsOptimal(int n) {
    // Divisors always occur in pairs: (i, n / i).
    // Example for 36: (1, 36), (2, 18), (3, 12), (4, 9), (6, 6)
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(sqrt(N)) to find divisors + O(K log K) to sort them,
    //    where K is the total number of divisors (K is very small, at most ~1344 for 32-bit int).
    // 2. Space Complexity: O(K) — stores divisors in a vector so they can be sorted.
    // 3. PERFECT SQUARE TRAP: For n = 36 and i = 6, both i and (n / i) equal 6.
    //    Always check if ((n / i) != i) before pushing the second factor so it isn't duplicated.
    // 4. Loop Condition Tip: Use (1LL * i * i <= n) instead of (i <= sqrt(n)) to avoid
    //    calling sqrt() repeatedly and prevent integer overflow near INT_MAX.

    if (n <= 0) return;

    vector<int> divisors;

    // Step 1: Collect all divisor pairs up to sqrt(n) — O(sqrt(N))
    for (int i = 1; 1LL * i * i <= n; i++) {
        if (n % i == 0) {
            divisors.push_back(i);          // First factor

            if ((n / i) != i) {             // Avoid duplicate for perfect squares
                divisors.push_back(n / i);  // Paired second factor
            }
        }
    }

    // Step 2: Sort to print in ascending order — O(K log K)
    sort(divisors.begin(), divisors.end());

    for (int d : divisors) {
        cout << d << " ";
    }
    cout << endl;
}