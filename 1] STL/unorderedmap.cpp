#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

void explainUnorderedMap() {
    // Stores {key, value} pairs with UNIQUE KEYS in NO PARTICULAR ORDER (hashed)
    // Internally implemented as a Hash Table (buckets + chaining)
    // KEY TAKEAWAYS:
    // 1. Time Complexity: insert, erase, find, count, and [] take O(1) on AVERAGE.
    //    Worst case is O(N) (rare hash collisions; in competitive programming, anti-hash
    //    tests can trigger O(N), where regular map<int,int> is safer).
    // 2. NO lower_bound() or upper_bound(): keys are unsorted, so these don't exist.
    // 3. Key limitation: cannot use pair<int,int> or vector<int> as keys by default
    //    (requires a custom hash function; use map<pair<int,int>, int> instead).
    // 4. Default go-to container in DSA for frequency counting and O(1) lookups.

    unordered_map<int, int> ump;

    // 1. INSERTION — O(1) average
    ump[1] = 10;           // {{1, 10}}
    ump.emplace(3, 30);    // {{3, 30}, {1, 10}} (order is arbitrary)
    ump.insert({2, 20});   // {{2, 20}, {3, 30}, {1, 10}}

    // 2. CLASSIC DSA PATTERN: Frequency Counting
    vector<int> arr = {1, 2, 1, 3, 2, 1};
    unordered_map<int, int> freq;
    for (int x : arr) {
        freq[x]++;         // Auto-initializes missing keys to 0 and increments
    }
    // freq now holds: 1 -> 3, 2 -> 2, 3 -> 1

    // 3. SEARCHING & ERASING — O(1) average
    if (ump.find(2) != ump.end()) {
        cout << ump[2] << endl; // 20
    }

    int exists = ump.count(3);  // Returns 1 if present, 0 if absent
    ump.erase(2);               // Deletes key 2 in O(1) average

    // Other functions match map: begin, end, size, empty, swap, clear
}