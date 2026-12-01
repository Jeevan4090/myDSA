#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <unordered_map>
using namespace std;

// ============================================================================
// 1. ARRAY HASHING LIMITATIONS (Max Size Rules)
// ============================================================================
// When using an integer array 'int hash[MAX]' for frequency counting:
//
// - INSIDE main() (Stack Memory):
//   * int array:  max size is ~10^6 (1,000,000)
//   * bool array: max size is ~10^7 (10,000,000)
//   -> Going beyond this inside main() throws a Segmentation Fault (Stack Overflow).
//
// - GLOBALLY declared outside main() (Data/BSS Segment):
//   * int array:  max size is ~10^7 (10,000,000)
//   * bool array: max size is ~10^8 (100,000,000)
//   (Bonus: global arrays are automatically initialized to 0!)
//
// - WHY USE MAPS INSTEAD?
//   If array values can go up to 10^9 or 10^12 (or are negative), you CANNOT allocate
//   hash[10^9] even globally. Maps only store elements that actually appear in the input.

// ============================================================================
// 2. CHARACTER HASHING (Strings)
// ============================================================================
// Never need map/unordered_map for characters because ASCII has at most 256 characters!
// - Lowercase only ('a' to 'z'): int hash[26] = {0};  -> index using (ch - 'a')
// - Uppercase only ('A' to 'Z'): int hash[26] = {0};  -> index using (ch - 'A')
// - All ASCII characters:        int hash[256] = {0}; -> index directly using (ch)
//   (Auto-casts char to its ASCII integer value, e.g., 'a' -> 97, 'A' -> 65.)
void explainCharHashing() {
    string s;
    cin >> s;

    // Case A: Lowercase letters only ('a' - 'z')
    int lowerHash[26] = {0};
    for (int i = 0; i < s.size(); i++) {
        lowerHash[s[i] - 'a']++; // Maps 'a'->0, 'b'->1, ..., 'z'->25
    }

    // Case B: All ASCII characters (uppercase, lowercase, digits, symbols)
    int asciiHash[256] = {0};
    for (char ch : s) {
        asciiHash[ch]++;         // Uses ASCII value directly as index
    }

    int q;
    cin >> q;
    while (q--) {
        char ch;
        cin >> ch;
        cout << asciiHash[ch] << endl; // O(1) lookup
    }
}

// ============================================================================
// 3. MAP vs UNORDERED_MAP (When to use which)
// ============================================================================
// - Default choice -> unordered_map<int, int>:
//   * Time Complexity: O(1) average for insert, lookup, and erase.
//   * Worst case is O(N) due to hash collisions (triggered only by specially crafted
//     anti-hash test cases in competitive programming).
//   * Limitation: Keys must be primitive/hashable types (int, long long, string, char).
//     Cannot use pair<int,int> or vector<int> as keys without a custom hash function.
//
// - Fallback / Ordered choice -> map<int, int>:
//   * Time Complexity: O(log N) in ALL cases (best, average, AND worst).
//   * Switch to map<int, int> if:
//     1. unordered_map gives Time Limit Exceeded (TLE) on anti-hash test cases.
//     2. You need keys stored in sorted order (or need lower_bound / upper_bound).
//     3. Your key is a pair<int, int> or vector<int>.
void explainNumberHashing() {
    int n;
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // Pre-computation (Building the frequency map)
    // - Using map:           O(N log N) total (N insertions * O(log N))
    // - Using unordered_map: O(N) average total (N insertions * O(1))
    unordered_map<int, int> mpp;
    for (int i = 0; i < n; i++) {
        mpp[arr[i]]++;
    }

    // Iterate over the map (order is arbitrary in unordered_map, sorted in map)
    for (auto it : mpp) {
        cout << it.first << " -> " << it.second << endl;
    }

    // Answering Q queries
    int q;
    cin >> q;
    while (q--) {
        int number;
        cin >> number;
        // Fetch frequency: O(1) avg in unordered_map | O(log N) in map
        cout << mpp[number] << endl;
    }
}

int main() {
    explainNumberHashing();
    // explainCharHashing();
    return 0;
}