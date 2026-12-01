#include <iostream>
#include <string>
using namespace std;

// void printName(string name, int count, int n) {
//     // KEY TAKEAWAYS:
//     // 1. Time Complexity: O(N) — the function is called N times, doing O(1) work per call.
//     // 2. Space Complexity: O(N) — auxiliary stack space for N active recursive calls
//     //    waiting in the call stack until the base case hits.
//     // 3. Base Case Rule: Always place the base case at the very top of the function;
//     //    without it, recursion runs infinitely and causes a Stack Overflow (Segmentation Fault).
//     // 4. Clean Call Tip: Pass (count + 1) directly in the recursive call instead of
//     //    mutating the variable beforehand (and pass 'const string&' in larger code to avoid copying).

//     if (count > n) return;              // Base Case: stop once we exceed N
//     cout << name << endl;               // Action
//     printName(name, count + 1, n);      // Recursive Call moving toward base case
// }

// int main() {
//     string name = "jeevan";
//     int n = 5;
//     printName(name, 1, n);
//     return 0;
// }


// #include <iostream>
// using namespace std;

// // Approach 1: Print 1 to N (Standard Recursion — prints going DOWN the call stack)
// void print1ToN(int i, int n) {
//     // KEY TAKEAWAYS:
//     // 1. Time Complexity: O(N) — executes N recursive calls, doing O(1) work per call.
//     // 2. Space Complexity: O(N) — auxiliary call stack space for N pending function frames.
//     // 3. Uninitialized Variable Trap: Always initialize 'n' (e.g., cin >> n) before calling;
//     //    passing an uninitialized local 'int n;' reads garbage memory (Undefined Behavior).

//     if (i > n) return;          // Base Case
//     cout << i << endl;          // Action happens BEFORE recursive call (1 -> 2 -> ... -> N)
//     print1ToN(i + 1, n);        // Move forward toward base case
// }

// // Approach 2: Print N to 1 using Backtracking (prints coming BACK UP the call stack)
// void printNTo1Backtrack(int i, int n) {
//     // KEY TAKEAWAYS:
//     // 1. Backtracking Pattern: Placing cout AFTER the recursive call delays execution until
//     //    the base case is reached and stack frames start unwinding (N -> ... -> 2 -> 1).
//     // 2. Same Time & Space Complexity: O(N) time and O(N) auxiliary call stack space.

//     if (i > n) return;          // Base Case
//     printNTo1Backtrack(i + 1, n); // Reach the end first
//     cout << i << endl;          // Action happens AFTER recursive call returns
// }

// int main() {
//     int n;
//     cin >> n;                   // Read n from user (fixes uninitialized 'n')

//     print1ToN(1, n);
//     printNTo1Backtrack(1, n);
//     return 0;
// }