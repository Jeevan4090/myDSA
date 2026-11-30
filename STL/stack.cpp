#include <iostream>
#include <stack>
using namespace std;

void explainStack() {
    // LIFO: Last-In, First-Out
    // All operations take O(1) time complexity
    //1. Strict access: NO indexing (st[0] invalid) and NO iterators (begin/end don't exist).
    // 2. pop() returns void: always read st.top() BEFORE calling st.pop().
    // 3. Empty guard: calling top() or pop() when st.empty() is true causes a crash (UB).
    //    Always check if (!st.empty()) first.
    // 4. Container adapter: wraps a deque under the hood by default.
    stack<int> st;

    st.push(1);      // {1}
    st.push(2);      // {2, 1}
    st.push(3);      // {3, 2, 1}
    st.push(3);      // {3, 3, 2, 1}
    st.emplace(5);   // {5, 3, 3, 2, 1}  (5 is at the top)

    cout << st.top() << endl;  // 5 (views the top element without removing it)

    st.pop();                  // Removes 5 -> {3, 3, 2, 1}

    cout << st.top() << endl;  // 3
    cout << st.size() << endl; // 4
    cout << st.empty() << endl;// 0 (false)

    stack<int> st1, st2;
    st1.swap(st2);             // Swaps contents of st1 and st2 in O(1)
}