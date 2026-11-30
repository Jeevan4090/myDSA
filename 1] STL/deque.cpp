#include <iostream>
#include <deque>
using namespace std;

void explainDeque() {
    // Double-Ended Queue: fast insertion/deletion at BOTH ends + random access
    deque<int> dq;

    dq.push_back(1);      // {1}
    dq.emplace_back(2);   // {1, 2}

    dq.push_front(4);     // {4, 1, 2}
    dq.emplace_front(3);  // {3, 4, 1, 2}

    // Removing from both ends
    dq.pop_back();        // {3, 4, 1}
    dq.pop_front();       // {4, 1}

    // Accessing front, back, and by index
    cout << dq.front() << " " << dq.back() << endl; // 4 1
    cout << dq[0] << endl;                          // 4 (random access works!)

    // Rest of the functions are the same as vector:
    // begin, end, rbegin, rend, clear, insert, size, swap, empty
    // 1. Best of both worlds: O(1) insertion/deletion at BOTH front & back,
    //    PLUS O(1) random access (dq[i] and dq.begin() + 2 both work).
    // 2. Not contiguous memory: stores data in multiple fixed-size chunks,
    //    so it doesn't reallocate and copy the entire array when growing.
    // 3. Best used for: sliding window problems & queue/stack hybrids.
}