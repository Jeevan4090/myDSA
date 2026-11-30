#include <iostream>
#include <list>
using namespace std;

void explainList() {
    // Implemented as a doubly linked list internally
    list<int> ls;

    ls.push_back(2);      // {2}
    ls.emplace_back(3);   // {2, 3}

    // Main advantage over vector: O(1) insertion at the front
    ls.push_front(4);     // {4, 2, 3}
    ls.emplace_front(5);  // {5, 4, 2, 3}

    // Accessing & removing from both ends
    cout << ls.front() << " " << ls.back() << endl; // 5 3
    ls.pop_front();       // {4, 2, 3}
    ls.pop_back();        // {4, 2}

    // Rest of the functions are the same as vector:
    // begin, end, rbegin, rend, clear, insert, size, swap, empty
    // 2. No random access: ls[0] or ls.begin() + 2 is INVALID.
    //    You can only move step-by-step using it++ or it--.
}