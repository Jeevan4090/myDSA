#include <iostream>
#include <vector>
using namespace std;

// ============================================================================
// MERGE SORT — O(N log N) Time | O(N) Auxiliary Space
// ============================================================================
// Core Idea (Divide & Conquer):
// 1. DIVIDE: Recursively split the array into two halves until single elements remain
//    (a 1-element array is already sorted).
// 2. MERGE: Merge two sorted halves back together in sorted order using a temporary vector.
//
// KEY TAKEAWAYS:
// 1. Time Complexity: O(N log N) in ALL cases (Best, Average, AND Worst).
//    - Splitting takes log2(N) levels; merging across each level takes O(N) work.
// 2. Space Complexity: O(N) auxiliary space for the temporary 'temp' vector during merge
//    (+ O(log N) recursion call stack space).
// 3. Stability: Merge Sort is a STABLE sort (preserves relative order of equal elements
//    when using '<=' during comparison: arr[left] <= arr[right]).
// 4. Classic DSA Extension: The exact same merge step solves "Count Inversions" in O(N log N).

void merge(vector<int>& arr, int low, int mid, int high) {
    vector<int> temp;           // Temporary array to store merged sorted elements
    int left = low;             // Starting pointer of left sorted half  [low ... mid]
    int right = mid + 1;        // Starting pointer of right sorted half [mid+1 ... high]

    // Compare elements from both halves and push the smaller one into temp
    while (left <= mid && right <= high) {
        if (arr[left] <= arr[right]) { // '<=' keeps the sort STABLE
            temp.push_back(arr[left]);
            left++;
        } else {
            temp.push_back(arr[right]);
            right++;
        }
    }

    // Copy any remaining elements from the left half
    while (left <= mid) {
        temp.push_back(arr[left]);
        left++;
    }

    // Copy any remaining elements from the right half
    while (right <= high) {
        temp.push_back(arr[right]);
        right++;
    }

    // Copy sorted elements back from temp into original array [low ... high]
    // INDEX TRAP: temp is 0-indexed, while original array segment starts at 'low' -> temp[i - low]
    for (int i = low; i <= high; i++) {
        arr[i] = temp[i - low];
    }
}

void mergeSort(vector<int>& arr, int low, int high) {
    // Base Case: 0 or 1 element is already sorted
    if (low >= high) return;

    int mid = low + (high - low) / 2; // Prevents (low + high) integer overflow

    mergeSort(arr, low, mid);         // Sort left half  [low ... mid]
    mergeSort(arr, mid + 1, high);    // Sort right half [mid+1 ... high]
    merge(arr, low, mid, high);       // Merge both sorted halves
}

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    mergeSort(arr, 0, n - 1);

    for (int x : arr) {
        cout << x << " ";
    }
    cout << endl;
    return 0;
}