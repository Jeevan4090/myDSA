#include <iostream>
#include <unordered_set>
using namespace std;

void explainUnorderedSet() {
    // Stores UNIQUE elements in NO PARTICULAR ORDER (random/hashed order)
    // Internally implemented as a Hash Table (using buckets + chaining)
    // KEY TAKEAWAYS:
    // 1. Time Complexity: insert, erase, find, count take O(1) on AVERAGE.
    //    Worst case is O(N) (happens very rarely due to heavy hash collisions).
    // 2. NO lower_bound() or upper_bound(): elements are not sorted, so these don't exist.
    // 3. No reverse iterators (rbegin/rend don't exist) and no random access (ust[0] invalid).
    // 4. Key limitation: cannot store complex types like pair<int,int> by default
    //    (requires writing a custom hash function; use regular set<pair<int,int>> instead).

    unordered_set<int> ust;

    // 1. INSERTION — O(1) average
    ust.insert(2);      // {2}
    ust.emplace(1);     // {1, 2} (order is arbitrary, NOT guaranteed)
    ust.insert(2);      // {1, 2} (duplicate ignored)
    ust.insert(4);      // {4, 1, 2}
    ust.insert(3);      // {3, 4, 1, 2}

    // 2. SEARCHING — O(1) average
    auto it = ust.find(3);        // Returns iterator pointing to 3
    auto itMissing = ust.find(6); // Not found -> returns ust.end()

    int cnt = ust.count(1);       // Returns 1 if present, 0 if absent

    // 3. ERASING — O(1) average
    ust.erase(4);                 // Erases by value

    auto itDel = ust.find(2);
    if (itDel != ust.end()) {
        ust.erase(itDel);         // Erases by iterator
    }

    // 4. TRAVERSAL (order will look arbitrary)
    for (auto val : ust) {
        cout << val << " ";
    }
    cout << endl;

    // Other functions match set: begin, end, size, empty, swap, clear
}