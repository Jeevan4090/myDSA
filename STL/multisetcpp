#include <iostream>
#include <set> // multiset is also inside <set>
using namespace std;

void explainMultiset() {
    // Stores elements in SORTED (ascending) order, ALLOWS DUPLICATES
    // Internally implemented as a Self-Balancing BST (Red-Black Tree)
    // KEY TAKEAWAYS:
    // 1. Time Complexity: insert, find, lower_bound, upper_bound take O(log N).
    //    count(x) takes O(log N + k) where k is the number of occurrences of x.
    // 2. CRITICAL ERASE TRAP: ms.erase(val) deletes ALL occurrences of val!
    //    To delete ONLY ONE occurrence, pass an iterator: ms.erase(ms.find(val)).
    //    (Always check if (it != ms.end()) before erasing by iterator to avoid a crash.)
    // 3. No random access: ms[0] or ms.begin() + 2 is INVALID.
    // 4. Immutable elements: values cannot be modified in-place via iterators.

    multiset<int> ms;

    // 1. INSERTION (duplicates are kept and sorted)
    ms.insert(1);      // {1}
    ms.insert(1);      // {1, 1}
    ms.emplace(1);     // {1, 1, 1}
    ms.insert(2);      // {1, 1, 1, 2}
    ms.insert(2);      // {1, 1, 1, 2, 2}

    // 2. SEARCHING & COUNTING
    int cnt = ms.count(1);    // Returns 3 (actual frequency, unlike set's 0 or 1)
    auto it = ms.find(1);     // Returns iterator to the FIRST occurrence of 1

    // 3. ERASING (By Value vs By Iterator)
    ms.erase(1);              // Erases ALL 1s -> {2, 2}

    ms = {1, 1, 1, 2, 2};
    auto itOne = ms.find(1);
    if (itOne != ms.end()) {
        ms.erase(itOne);      // Erases ONLY ONE 1 -> {1, 1, 2, 2} in amortized O(1)
    }

    // Range erase: [it1, it2) (it2 is excluded)
    auto it1 = ms.find(1);
    auto it2 = ms.find(2);
    ms.erase(it1, it2);       // Erases all 1s up to first 2 -> {2, 2}

    // 4. LOWER BOUND & UPPER BOUND — O(log N)
    ms = {10, 20, 20, 20, 30};
    auto lb = ms.lower_bound(20); // Points to the FIRST 20 (index 1)
    auto ub = ms.upper_bound(20); // Points to 30 (first element strictly > 20)

    // Other functions match set/vector: begin, end, rbegin, rend, size, empty, swap, clear
}