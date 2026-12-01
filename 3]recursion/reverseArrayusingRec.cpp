//1]reverse an array
#include <iostream>
#include <vector>
#include <algorithm> // for swap
using namespace std;

// Approach 1: Two Pointers (left & right moving inward)
void reverseTwoPointers(int left, int right, vector<int>& arr) {
    // KEY TAKEAWAYS:
    // 1. Time Complexity: O(N/2) -> O(N) — performs N/2 swaps, doing O(1) work per call.
    // 2. Space Complexity: O(N/2) -> O(N) — auxiliary call stack space for N/2 frames.
    // 3. Pass by Reference (&): Always pass 'vector<int>& arr' by reference so swaps
    //    modify the original vector in-place instead of copying it on every call.
    // 4. Right Index Trap: Always start 'right' at (n - 1), NOT 'n' (which is out of bounds).

    if (left >= right) return;                  // Base Case: pointers met or crossed

    swap(arr[left], arr[right]);                // Swap extreme elements
    reverseTwoPointers(left + 1, right - 1, arr); // Move both pointers inward
}

// Approach 2: Single Pointer (i and n - i - 1)
void reverseSinglePointer(int i, vector<int>& arr) {
    // KEY TAKEAWAYS:
    // 1. Mirror Index Formula: For any index 'i' from the left, its mirror index from
    //    the right is always (n - i - 1).
    // 2. Base Case: Stop once 'i' reaches the middle (i >= n / 2); going past n / 2
    //    would swap everything back to its original position!

    int n = arr.size();
    if (i >= n / 2) return;                     // Base Case: reached the middle

    swap(arr[i], arr[n - i - 1]);               // Swap with mirror element
    reverseSinglePointer(i + 1, arr);           // Advance single pointer
}

int main() {
    int n;
    cin >> n;                                   // Read 'n' BEFORE creating the container

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    reverseTwoPointers(0, n - 1, arr);          // Pass n - 1 as the last valid index
    // reverseSinglePointer(0, arr);            // Alternative single-pointer call

    for (int x : arr) {
        cout << x << " ";
    }
    cout << endl;
    return 0;
}