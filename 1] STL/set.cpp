#include <iostream>
#include <set>
using namespace std;

void explainSet() {
    // Stores UNIQUE elements in SORTED (ascending) order
    // Internally implemented as a Self-Balancing BST (Red-Black Tree)
    // KEY TAKEAWAYS:
    // 1. Time Complexity: insert, erase(val), find, count, lower_bound, upper_bound all take O(log N).
    // 2. Unique & Immutable: duplicates are ignored; elements cannot be modified in-place
    //    (to update a value, erase the old one and insert the new one).
    // 3. No random access: st[0] or st.begin() + 2 is INVALID (bidirectional iterators only).
    // 4. Always use st.lower_bound(x) (O(log N)), NOT lower_bound(st.begin(), st.end(), x) (O(N)).

    set<int> st;

    // 1. INSERTION
    st.insert(1);      // {1}
    st.emplace(2);     // {1, 2}
    st.insert(2);      // {1, 2} (duplicate ignored)
    st.insert(4);      // {1, 2, 4}
    st.insert(3);      // {1, 2, 3, 4} (automatically sorted)

    // 2. SEARCHING — O(log N)
    auto it = st.find(3);        // Returns an iterator pointing to 3
    auto itMissing = st.find(6); // Not found -> returns st.end()

    int cnt = st.count(1);       // Returns 1 if present, 0 if absent (since elements are unique)

    // 3. ERASING
    st.erase(4);                 // Erases by value -> {1, 2, 3} in O(log N)

    auto itDel = st.find(2);
    st.erase(itDel);             // Erases by iterator -> {1, 3} in amortized O(1)

    // Range erase: [it1, it2) (it2 is excluded)
    st = {10, 20, 30, 40, 50};
    auto it1 = st.find(20);
    auto it2 = st.find(40);
    st.erase(it1, it2);          // Removes 20, 30 -> {10, 40, 50}

    // 4. LOWER BOUND & UPPER BOUND — O(log N)
    // Set is currently {10, 40, 50}
    auto lb = st.lower_bound(40); // First element >= 40 -> points to 40
    auto ub = st.upper_bound(40); // First element >  40 -> points to 50
    // If no such element exists, both return st.end()
    // Both use binary search under the hood to find positions in a sorted container in log(n) and return an iterator pointing to the result.
    // Other functions match vector: begin, end, rbegin, rend, size, empty, swap, clear
    // lb -  finds first elemnt greater than equal to 
    // ub- finds first element strictly grater than equal to
}