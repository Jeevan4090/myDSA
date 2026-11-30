#include <iostream>
#include <vector>
#include <utility> // for pair
using namespace std;

void explainVectors() {
    // 1. DECLARATION & INSERTION
    vector<int> v;
    v.push_back(1);      // Adds 1 to the end
    v.emplace_back(2);   // Faster for complex objects: constructs directly in-place
                         // (avoids creating a temporary object + copying/moving it)

    vector<pair<int, int>> pr;
    pr.push_back({1, 2});   // Requires curly braces {} to create a temporary pair
    pr.emplace_back(1, 2);  // No braces needed; passes args straight to pair's constructor

    vector<int> vec(5, 100); // [100, 100, 100, 100, 100]
    vector<int> vec2(vec);   // Deep copies entire vec into vec2

    // 2. ITERATORS
    vector<int>::iterator it1 = v.begin(); // Points to first element (index 0)
    it1++;                                 // Moves to index 1
    cout << *(it1) << endl;

    vector<int>::iterator it2 = v.end();           // Points JUST AFTER the last element
    vector<int>::reverse_iterator it3 = v.rbegin();// Points to last element (it3++ moves backwards)
    vector<int>::reverse_iterator it4 = v.rend();  // Points JUST BEFORE the first element

    // 3. TRAVERSAL (3 ways)
    for (vector<int>::iterator it = v.begin(); it != v.end(); it++) {
        cout << *(it) << " ";
    }
    for (auto it = v.begin(); it != v.end(); it++) {
        cout << *(it) << " ";
    }
    for (auto val : v) { // Range-based for loop (cleanest)
        cout << val << " ";
    }
    cout << endl;

    // 4. ERASING ELEMENTS  — syntax: erase(start, end) -> [start, end) (end is excluded)
    vector<int> arr = {10, 20, 30, 40, 50, 60, 70};

    arr.erase(arr.begin() + 1);                  // Removes 20 -> [10, 30, 40, 50, 60, 70]
    arr.erase(arr.begin() + 2, arr.begin() + 4); // Removes index 2 & 3 (40, 50) -> [10, 30, 60, 70]

    // 5. INSERTING ELEMENTS
    arr.insert(arr.begin() + 1, 20);             // [10, 20, 30, 60, 70]
    
    vector<int> copyVec(3, 100);                 // [100, 100, 100]
    arr.insert(arr.begin(), copyVec.begin(), copyVec.end());
    // Result: [100, 100, 100, 10, 20, 30, 60, 70]

    // 6. COMMON UTILITY FUNCTIONS
    cout << arr.size() << endl; // Returns number of elements
    arr.pop_back();             // Removes last element (70)

    vector<int> v1 = {1, 2}, v2 = {3, 4};
    v1.swap(v2);                // v1 = [3, 4], v2 = [1, 2]

    arr.clear();                // Erases all elements (size becomes 0)
    cout << arr.empty() << endl;// Returns true (1) if empty, false (0) otherwise
}

int main() {
    explainVectors();
    return 0;
}