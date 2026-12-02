//bruteforce and optimal
#include <iostream>
#include <vector>
#include <algorithm> // for sort, max
using namespace std;

// ============================================================================
// APPROACH 1: BRUTE FORCE (Sorting)
// ============================================================================
// Core Idea:
// Sort the entire array in ascending order. Once sorted, the largest element
// sits at the very last index (n - 1).
//
// KEY TAKEAWAYS:
// 1. Time Complexity: O(N log N) — dominated by std::sort().
// 2. Space Complexity: O(1) auxiliary space (modifies array in-place).
// 3. Drawback: Overkill! Sorting rearranges every element just to find one value,
//    and mutates the original input array.
int findMaxBrute(vector<int>& arr) {
    sort(arr.begin(), arr.end());
    return arr[arr.size() - 1]; // or arr.back()
}

// ============================================================================
// APPROACH 2: OPTIMAL (Single Traversal / Maintain Running Max)
// ============================================================================
// Core Idea:
// Assume the first element (arr[0]) is the maximum. Walk through the rest of
// the array from index 1 to n - 1, updating 'maxi' whenever a larger element
// is found.
//
// KEY TAKEAWAYS:
// 1. Time Complexity: O(N) — inspects every element exactly once (optimal, since
//    any element could be the maximum).
// 2. Space Complexity: O(1) — only uses a single variable 'maxi', and leaves
//    the original array untouched.
// 3. Edge-Case Trap (Negative Numbers): Always initialize 'maxi = arr[0]' (or
//    INT_MIN), NEVER 'maxi = 0'! If all elements are negative (e.g., [-5, -2, -9]),
//    initializing to 0 would falsely return 0.
int findMaxOptimal(const vector<int>& arr) {
    int maxi = arr[0]; // Safe initialization for both positive and negative arrays

    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] > maxi) {
            maxi = arr[i];
        }
        // STL shorthand: maxi = max(maxi, arr[i]);
    }
    return maxi;
}

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // STL one-liner (for reference): *max_element(arr.begin(), arr.end())
    cout << "Optimal Max: " << findMaxOptimal(arr) << endl;
    cout << "Brute Max:   " << findMaxBrute(arr) << endl;

    return 0;
}