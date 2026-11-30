#include <iostream>
#include <queue>
#include <vector>
#include <functional> // for greater<int>
using namespace std;

void explainPriorityQueue() {
    // Internally implemented as a Binary Heap (tree structure), NOT a linear container
    // KEY TAKEAWAYS:
    // 1. Default is Max-Heap: the largest element always stays at the top().
    // 2. Time Complexities: push() and pop() take O(log N) time; top() takes O(1) time.
    // 3. Strict access: NO indexing (pq[0] invalid) and NO iterators (begin/end don't exist).
    // 4. pop() returns void & empty guard: always read pq.top() BEFORE calling pq.pop(),
    //    and check if (!pq.empty()) first to avoid a crash (UB).
    // 5. Best used for: Dijkstra's algorithm, Prim's MST, and Top-K element problems.

    // --- 1. MAX-HEAP (Default) ---
    priority_queue<int> pq;

    pq.push(5);       // {5}
    pq.push(2);       // {5, 2}
    pq.push(8);       // {8, 5, 2}
    pq.emplace(10);   // {10, 8, 5, 2} (10 is at the top)

    cout << pq.top() << endl;  // 10 (views largest element in O(1))

    pq.pop();                  // Removes 10 -> {8, 5, 2} in O(log N)
    cout << pq.top() << endl;  // 8

    // size(), swap(), and empty() work the exact same as stack/queue

    // --- 2. MIN-HEAP (Smallest element at the top) ---
    priority_queue<int, vector<int>, greater<int>> minPq;

    minPq.push(5);     // {5}
    minPq.push(2);     // {2, 5}
    minPq.push(8);     // {2, 5, 8}
    minPq.emplace(10); // {2, 5, 8, 10} (2 is at the top)

    cout << minPq.top() << endl; // 2 (views smallest element in O(1))
}