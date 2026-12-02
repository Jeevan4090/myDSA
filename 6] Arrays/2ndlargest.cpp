#include <iostream>
#include <vector>
#include <algorithm> // for sort
#include <climits>   // for INT_MIN
using namespace std;

// ============================================================================
// APPROACH 1: BRUTE FORCE — O(N log N + N) Time | O(1) Space
// ============================================================================
// Core Idea:
// Sort the array in ascending order. The largest element is arr[n - 1],
// NOT necessarily arr[n - 2] because of duplicates (e.g., [1, 2, 4, 7, 7]).
// Walk backwards from (n - 2) until you find the first element != largest.
int secondLargestBrute(vector<int>& arr) {
    int n = arr.size();
    if (n < 2) return -1;

    sort(arr.begin(), arr.end()); // O(N log N)
    int largest = arr[n - 1];

    // Worst-case O(N) scan if all elements are identical (e.g., [5, 5, 5, 5])
    for (int i = n - 2; i >= 0; i--) {
        if (arr[i] != largest) {
            return arr[i];
        }
    }
    return -1; // All elements were equal -> no second largest exists
}

// ============================================================================
// APPROACH 2: BETTER (Two-Pass Traversal) — O(2N) Time | O(1) Space
// ============================================================================
// Core Idea:
// Pass 1: Find the largest element in O(N).
// Pass 2: Find the largest element that is strictly != 'largest' in O(N).
int secondLargestBetter(const vector<int>& arr) {
    int n = arr.size();
    if (n < 2) return -1;

    // Pass 1: Find largest
    int largest = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > largest) {
            largest = arr[i];
        }
    }

    // Pass 2: Find second largest
    int slargest = INT_MIN;
    for (int i = 0; i < n; i++) {
        if (arr[i] > slargest && arr[i] != largest) {
            slargest = arr[i];
        }
    }

    return (slargest == INT_MIN) ? -1 : slargest;
}

// ============================================================================
// APPROACH 3: OPTIMAL (Single-Pass Traversal) — O(N) Time | O(1) Space
// ============================================================================
// Core Idea:
// Maintain 'largest' and 'slargest' simultaneously in one pass:
// - If arr[i] > largest: the old 'largest' gets demoted to 'slargest',
//   and arr[i] becomes the new 'largest'.
// - Else if arr[i] < largest && arr[i] > slargest: arr[i] beats 'slargest'
//   without tying 'largest' (strict '<' prevents duplicates from overwriting slargest).
//
// KEY TAKEAWAYS:
// 1. Time Complexity: O(N) — single pass, no sorting, no extra array.
// 2. Space Complexity: O(1).
// 3. Edge-Case Trap (Negative Numbers): Use 'slargest = INT_MIN' instead of '-1'
//    if the array can contain negative numbers (e.g., [-10, -5, -2]). If only
//    non-negative integers exist (standard GFG/Striver constraint), '-1' works.
int secondLargestOptimal(const vector<int>& arr) {
    int n = arr.size();
    if (n < 2) return -1;

    int largest = arr[0];
    int slargest = INT_MIN; // Use -1 if array only has non-negative numbers

    for (int i = 1; i < n; i++) {
        if (arr[i] > largest) {
            slargest = largest;
            largest = arr[i];
        } else if (arr[i] < largest && arr[i] > slargest) {
            slargest = arr[i];
        }
    }

    return (slargest == INT_MIN) ? -1 : slargest;
}

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << "Optimal: " << secondLargestOptimal(arr) << endl;
    cout << "Better:  " << secondLargestBetter(arr) << endl;
    cout << "Brute:   " << secondLargestBrute(arr) << endl;

    return 0;
}