#include <iostream>
#include <map>
#include <utility>
using namespace std;

void explainMap() {
    // Stores {key, value} pairs with UNIQUE KEYS in SORTED (ascending) order of keys
    // Internally implemented as a Self-Balancing BST (Red-Black Tree)
    // KEY TAKEAWAYS:
    // 1. Time Complexity: insert, erase, find, count, lower_bound, upper_bound, and [] take O(log N).
    // 2. Unique keys (values can duplicate): mp[key] = val overwrites an existing key's value,
    //    whereas mp.insert({key, val}) ignores it if the key already exists.
    // 3. CRITICAL BRACKET TRAP: Reading mp[key] when 'key' doesn't exist AUTOMATICALLY inserts
    //    {key, 0} into the map! Always use mp.find(key) or mp.count(key) to check existence safely.
    // 4. Iterator syntax: each item is a pair<const Key, Value>, so use it->first and it->second.

    // Different ways to declare a map:
    map<int, int> mp;
    map<int, pair<int, int>> mp2;
    map<pair<int, int>, int> mp3;

    // 1. INSERTION
    mp[1] = 2;             // {{1, 2}}
    mp.emplace(3, 1);      // {{1, 2}, {3, 1}}
    mp.insert({2, 4});     // {{1, 2}, {2, 4}, {3, 1}} (automatically sorted by key)

    mp3[{2, 3}] = 10;      // Works seamlessly because pair has a built-in '<' operator

    // 2. TRAVERSAL
    for (auto it : mp) {
        cout << it.first << " -> " << it.second << endl;
    }

    // 3. ACCESSING & SEARCHING — O(log N)
    cout << mp[1] << endl;       // Prints 2
    cout << mp[5] << endl;       // Prints 0 AND inserts {5, 0} into mp!

    auto it = mp.find(3);        // Points to {3, 1}
    if (it != mp.end()) {
        cout << it->second << endl; // Prints 1
    }

    auto itMissing = mp.find(9); // Not found -> returns mp.end()
    int cnt = mp.count(2);       // Returns 1 if key exists, 0 otherwise

    // 4. LOWER BOUND & UPPER BOUND (searches by KEY) — O(log N)
    auto lb = mp.lower_bound(2); // First pair with key >= 2 -> points to {2, 4}
    auto ub = mp.upper_bound(2); // First pair with key >  2 -> points to {3, 1}

    // 5. ERASING
    mp.erase(5);                 // Erases by key -> removes {5, 0} in O(log N)
    // erase(it), size(), swap(), empty(), clear() work the exact same as set
}