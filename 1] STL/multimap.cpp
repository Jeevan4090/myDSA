#include <iostream>
#include <map> // multimap is also inside <map>
using namespace std;

void explainMultimap() {
    // Stores {key, value} pairs in SORTED order of keys, ALLOWS DUPLICATE KEYS
    // Internally implemented as a Self-Balancing BST (Red-Black Tree)
    // KEY TAKEAWAYS:
    // 1. Duplicate keys allowed: multiple pairs can share the same key
    //    (sorted by key; equal keys stay in their insertion order).
    // 2. NO [] OPERATOR: mmp[key] = val is INVALID because keys aren't unique.
    //    Always use mmp.insert({key, val}) or mmp.emplace(key, val).
    // 3. Time Complexity: insert, find, lower_bound, upper_bound take O(log N).
    //    count(key) takes O(log N + k) where k is the number of matching keys.
    // 4. CRITICAL ERASE TRAP: mmp.erase(key) deletes ALL pairs with that key!
    //    To delete ONLY ONE pair, pass an iterator: mmp.erase(mmp.find(key)).

    multimap<int, int> mmp;

    // 1. INSERTION
    mmp.insert({1, 10});   // {{1, 10}}
    mmp.emplace(1, 20);    // {{1, 10}, {1, 20}}
    mmp.insert({2, 30});   // {{1, 10}, {1, 20}, {2, 30}}
    mmp.insert({1, 40});   // {{1, 10}, {1, 20}, {1, 40}, {2, 30}}

    // 2. SEARCHING & COUNTING
    int cnt = mmp.count(1);      // Returns 3
    auto it = mmp.find(1);       // Returns iterator to the FIRST pair with key 1 ({1, 10})

    // 3. ERASING (By Iterator vs By Key)
    if (it != mmp.end()) {
        mmp.erase(it);           // Deletes ONLY {1, 10} -> {{1, 20}, {1, 40}, {2, 30}}
    }
    mmp.erase(1);                // Deletes ALL remaining pairs with key 1 -> {{2, 30}}

    // 4. LOWER BOUND & UPPER BOUND — O(log N)
    mmp.insert({5, 100});
    mmp.insert({5, 200});
    auto lb = mmp.lower_bound(5); // Points to first pair with key >= 5 ({5, 100})
    auto ub = mmp.upper_bound(5); // Points to first pair with key >  5 (mmp.end())
}