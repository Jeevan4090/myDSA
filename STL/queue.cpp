#include <iostream>
#include <queue>
using namespace std;

void explainQueue() {
    // FIFO: First-In, First-Out | All operations take O(1) time complexity
    // KEY TAKEAWAYS:
    // 1. Strict two-end access: NO indexing (q[0] invalid) and NO iterators (begin/end don't exist).
    // 2. pop() returns void: always read q.front() BEFORE calling q.pop().
    // 3. Empty guard: calling front(), back(), or pop() when q.empty() is true causes a crash (UB).
    //    Always check if (!q.empty()) first.
    // 4. Best used for: BFS, level-order tree traversals, and task scheduling.
    queue<int> q;

    q.push(1);       // {1}
    q.push(2);       // {1, 2}
    q.emplace(4);    // {1, 2, 4} (1 is front, 4 is back)

    q.back() += 5;   // Modifies back element -> {1, 2, 9}
            cout << q.back() << endl;  // 9

    cout << q.front() << endl; // 1 (views front without removing)
    q.pop();                   // Removes 1 from front -> {2, 9}

    cout << q.front() << endl; // 2
    cout << q.size() << endl;  // 2
    cout << q.empty() << endl; // 0 (false)

    queue<int> q1, q2;
    q1.swap(q2);               // Swaps contents in O(1)
}