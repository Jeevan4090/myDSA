#include <iostream>
#include <vector>
#include <string>
#include <algorithm>  // for sort, next_permutation, prev_permutation
#include <functional> // for greater<int>
#include <utility>    // for pair
using namespace std;

// ============================================================================
// 1. SORT
// ============================================================================
void explainSort() {
    // Internally uses Introsort (hybrid of QuickSort, HeapSort, and InsertionSort)
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(N log N) in all cases (best, average, AND worst).
    // 2. Half-open range: sort(start, end) sorts [start, end) — 'end' is EXCLUDED.
    // 3. Works on arrays, vectors, strings, and deques (requires random-access iterators).
    //    (Note: list has its own ls.sort() member function because it lacks random access.)

    // --- 1. Sorting an Array ---
    int a[] = {4, 2, 5, 1, 3};
    int n = 5;

    sort(a, a + n);                    // {1, 2, 3, 4, 5} (ascending)
    sort(a, a + n, greater<int>());    // {5, 4, 3, 2, 1} (descending)

    // Partial sort (only sorts indices 2 and 3):
    int b[] = {10, 50, 40, 20, 30};
    sort(b + 2, b + 4);                // {10, 50, 20, 40, 30}

    // --- 2. Sorting a Vector ---
    vector<int> v = {4, 2, 5, 1, 3};
    sort(v.begin(), v.end());                 // {1, 2, 3, 4, 5} (ascending)
    sort(v.begin(), v.end(), greater<int>()); // {5, 4, 3, 2, 1} (descending)
    // Trick for descending without greater<int>(): sort(v.rbegin(), v.rend());
}

// ============================================================================
// 2. CUSTOM COMPARATOR ("MY WAY" SORT)
// ============================================================================
// Custom rule:
// 1. Sort by SECOND element in ascending order.
// 2. If second elements are equal, sort by FIRST element in descending order.
bool comp(pair<int, int> p1, pair<int, int> p2) {
    if (p1.second < p2.second) return true;   // Already in desired order
    if (p1.second > p2.second) return false;  // Needs to be swapped

    // Reaching here means p1.second == p2.second
    if (p1.first > p2.first) return true;     // Larger first element stays ahead
    return false;
}

void explainCustomSort() {
    // KEY TAKEAWAYS:
    // 1. Mental model: assume p1 currently appears BEFORE p2. Return 'true' if they
    //    are already in the right order, and 'false' if they should be swapped.
    // 2. Pass function name WITHOUT parentheses: sort(a, a + n, comp).
    // 3. STRICT WEAK ORDERING TRAP: NEVER use '<=' or '>=' in a comparator!
    //    Returning 'true' when two elements are equal causes undefined behavior (crash).

    pair<int, int> a[] = {{1, 2}, {2, 1}, {4, 1}};
    int n = 3;

    sort(a, a + n, comp);
    // Result: {{4, 1}, {2, 1}, {1, 2}}

    for (auto p : a) {
        cout << "{" << p.first << ", " << p.second << "} ";
    }
    cout << endl;
}

// ============================================================================
// 3. BUILT-IN POPCOUNT
// ============================================================================
void explainPopcount() {
    // Counts the number of set bits (1s) in the binary representation of a number
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(1) — compiles down to a single hardware CPU instruction.
    // 2. 64-BIT TRAP: __builtin_popcount(x) only works for 32-bit 'int'.
    //    For 'long long', ALWAYS add 'll': __builtin_popcountll(x) (otherwise upper bits get cut off!).
    // 3. Compiler note: GCC/Clang built-in (works in all competitive programming judges & Mac/Linux).

    int num = 7; // Binary: 111
    int cnt = __builtin_popcount(num);
    cout << cnt << endl;   // 3

    int num2 = 6; // Binary: 110
    cout << __builtin_popcount(num2) << endl; // 2

    long long bigNum = 165786578687LL;
    int bigCnt = __builtin_popcountll(bigNum); // Must use 'll' suffix for long long
    cout << bigCnt << endl;
}

// ============================================================================
// 4. NEXT PERMUTATION
// ============================================================================
void explainNextPermutation() {
    // Rearranges elements into the next lexicographically greater permutation in-place
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(N) per call (amortized O(1) across all N! permutations).
    // 2. Return value: returns 'true' if a next greater permutation exists;
    //    returns 'false' if it wrapped around from the highest back to the lowest (sorted) order.
    // 3. CRITICAL SORT RULE: To generate ALL permutations, ALWAYS sort the string/vector first!
    //    If you start at "231" without sorting, it only prints "231", "312", "321" and stops.

    string s = "231";

    // Step 1: Sort first so we start from the smallest permutation ("123")
    sort(s.begin(), s.end());

    // Step 2: Loop through all permutations
    do {
        cout << s << endl;
    } while (next_permutation(s.begin(), s.end()));

    // Output:
    // 123
    // 132
    // 213
    // 231
    // 312
    // 321

    // Bonus: prev_permutation(s.begin(), s.end()) goes in the reverse lexicographical direction
}

int main() {
    explainSort();
    explainCustomSort();
    explainPopcount();
    explainNextPermutation();
    return 0;
}