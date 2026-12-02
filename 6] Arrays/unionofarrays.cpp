#include <iostream>
#include <vector>
#include <set>
using namespace std;

// ============================================================================
// UNION OF TWO SORTED ARRAYS — DISTINCT ELEMENTS IN SORTED ORDER
// ============================================================================
// Problem: Given two sorted arrays 'a' (size n1) and 'b' (size n2), return a
// sorted list containing all DISTINCT elements present in either 'a' or 'b'.
// Example: a = [1, 1, 2, 3, 4, 5], b = [2, 3, 4, 4, 5, 6]
//          -> Union = [1, 2, 3, 4, 5, 6]
//
// KEY TAKEAWAYS:
// 1. Time Complexity:
//    - Brute Force (std::set): O(n1 log(n1 + n2) + n2 log(n1 + n2) + (n1 + n2))
//    - Optimal (Two-Pointer):  O(n1 + n2) — linear single pass!
// 2. Space Complexity:
//    - Brute Force: O(n1 + n2) auxiliary space for the set + O(n1 + n2) output.
//    - Optimal:     O(1) auxiliary space (only O(n1 + n2) to return the answer).
// 3. Duplicate Prevention Trap (Optimal): Before pushing a[i] or b[j] into
//    'unionArr', ALWAYS check 'unionArr.empty() || unionArr.back() != val' so
//    duplicates within the same array or across both arrays aren't added twice.
// 4. Leftover Elements Trap: After the main 'while (i < n1 && j < n2)' loop ends,
//    remember to drain BOTH remaining arrays with the exact same duplicate check!

// ============================================================================
// APPROACH 1: BRUTE FORCE (Using std::set — Works even on UNSORTED arrays!)
// Time: O((n1 + n2) log(n1 + n2)) | Space: O(n1 + n2)
// ============================================================================
vector<int> unionBrute(const vector<int>& a, const vector<int>& b) {
    set<int> st;

    // Insert all elements of array 'a' -> O(n1 log N)
    for (int x : a) {
        st.insert(x);
    }

    // Insert all elements of array 'b' -> O(n2 log N)
    for (int x : b) {
        st.insert(x);
    }

    // Copy unique sorted elements from set into result vector -> O(n1 + n2)
    vector<int> unionArr;
    for (int x : st) {
        unionArr.push_back(x);
    }

    return unionArr;
}

// ============================================================================
// APPROACH 2: OPTIMAL (Two-Pointer — Exploits the fact that both arrays are SORTED)
// Time: O(n1 + n2) | Space: O(1) auxiliary
// ============================================================================
vector<int> unionOptimal(const vector<int>& a, const vector<int>& b) {
    int n1 = a.size();
    int n2 = b.size();
    int i = 0, j = 0;
    vector<int> unionArr;

    // Step 1: Traverse both arrays simultaneously, always picking the smaller element
    while (i < n1 && j < n2) {
        if (a[i] <= b[j]) {
            if (unionArr.empty() || unionArr.back() != a[i]) {
                unionArr.push_back(a[i]);
            }
            i++;
        } else {
            if (unionArr.empty() || unionArr.back() != b[j]) {
                unionArr.push_back(b[j]);
            }
            j++;
        }
    }

    // Step 2: Drain any remaining elements from array 'a'
    while (i < n1) {
        if (unionArr.empty() || unionArr.back() != a[i]) {
            unionArr.push_back(a[i]);
        }
        i++;
    }

    // Step 3: Drain any remaining elements from array 'b'
    while (j < n2) {
        if (unionArr.empty() || unionArr.back() != b[j]) {
            unionArr.push_back(b[j]);
        }
        j++;
    }

    return unionArr;
}

int main() {
    int n1, n2;
    cin >> n1 >> n2;

    vector<int> a(n1), b(n2);
    for (int i = 0; i < n1; i++) cin >> a[i];
    for (int i = 0; i < n2; i++) cin >> b[i];

    vector<int> res = unionOptimal(a, b);
    for (int x : res) {
        cout << x << " ";
    }
    cout << endl;
    return 0;
} 