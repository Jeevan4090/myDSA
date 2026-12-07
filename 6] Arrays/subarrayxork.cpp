#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

/**
 * PROBLEM: Count Subarrays with Given XOR K
 * Given an array of integers 'arr' and an integer 'k', find the total number 
 * of contiguous subarrays whose bitwise XOR of all elements is equal to 'k'.
 */

class SubarrayXorSolutions {
public:

    // =========================================================================
    // APPROACH 1: BRUTE FORCE (3 Nested Loops)
    // =========================================================================
    // Logic:
    // - Generate all possible subarrays using start index 'i' and end index 'j'.
    // - For every subarray [i...j], run a third loop 'm' to compute its XOR.
    // - If XOR == k, increment count.
    //
    // Time Complexity:  O(N^3) -> Three nested loops.
    // Space Complexity: O(1) -> No extra space used.
    // Verdict:          TLE (Time Limit Exceeded) on almost all constraints.
    int subarraysWithXorBrute(vector<int>& arr, int k) {
        int n = arr.size();
        int count = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                int currentXor = 0;
                
                // Calculate XOR of subarray from index i to j
                for (int m = i; m <= j; m++) {
                    currentXor ^= arr[m];
                }

                if (currentXor == k) {
                    count++;
                }
            }
        }
        return count;
    }


    // =========================================================================
    // APPROACH 2: BETTER (2 Nested Loops / Running XOR)
    // =========================================================================
    // Logic:
    // - Eliminate the 3rd loop by maintaining a running XOR as 'j' expands.
    // - When moving from j to j+1, simply XOR the new element into currentXor.
    //
    // Time Complexity:  O(N^2) -> Two nested loops.
    // Space Complexity: O(1) -> No extra space used.
    // Verdict:          Passes small constraints (N <= 2000), TLE on N = 10^5.
    int subarraysWithXorBetter(vector<int>& arr, int k) {
        int n = arr.size();
        int count = 0;

        for (int i = 0; i < n; i++) {
            int currentXor = 0; // Reset running XOR for every new starting point 'i'
            
            for (int j = i; j < n; j++) {
                currentXor ^= arr[j]; // Extend subarray to j

                if (currentXor == k) {
                    count++;
                }
            }
        }
        return count;
    }


    // =========================================================================
    // APPROACH 3: OPTIMAL (Prefix XOR + Hash Map)
    // =========================================================================
    // Logic & Math Proof:
    // - Suppose prefix XOR up to current index is 'XR'.
    // - We want a trailing subarray ending at current index with XOR = 'k'.
    // - Let the prefix XOR before that subarray be 'x'.
    // - Then:  x ^ k = XR
    // - XORing both sides by 'k':  x ^ k ^ k = XR ^ k  =>  x = XR ^ k
    // - Therefore, the number of subarrays ending here with XOR = k equals the 
    //   number of times prefix XOR 'x' (i.e., XR ^ k) has appeared before.
    //
    // Time Complexity:  O(N) -> Single pass (assuming O(1) average hash map lookup).
    // Space Complexity: O(N) -> Hash map stores up to N distinct prefix XORs.
    // Verdict:          Optimal & Interview Standard.
    int subarraysWithXorOptimal(vector<int>& arr, int k) {
        int n = arr.size();
        int count = 0;
        int xr = 0; // Running prefix XOR

        // Map stores: { prefix_xor_value : frequency_of_occurrence }
        unordered_map<int, int> freqMap;

        // Base Case: A prefix XOR of 0 occurs once (empty prefix before index 0).
        // Handles cases where a subarray starting from index 0 itself has XOR == k.
        freqMap[0] = 1;

        for (int i = 0; i < n; i++) {
            // 1. Update running prefix XOR
            xr ^= arr[i];

            // 2. Calculate the required preceding prefix XOR 'x'
            int x = xr ^ k;

            // 3. If 'x' exists in map, add its frequency to total count
            if (freqMap.find(x) != freqMap.end()) {
                count += freqMap[x];
            }

            // 4. Record current prefix XOR in the map for future indices
            freqMap[xr]++;
        }

        return count;
    }
};

int main() {
    vector<int> arr = {4, 2, 2, 6, 4};
    int k = 6;

    SubarrayXorSolutions solver;

    cout << "Array: [4, 2, 2, 6, 4], Target K = " << k << "\n";
    cout << "----------------------------------------\n";
    cout << "1. Brute Force Count: " << solver.subarraysWithXorBrute(arr, k) << "\n";
    cout << "2. Better Count:      " << solver.subarraysWithXorBetter(arr, k) << "\n";
    cout << "3. Optimal Count:     " << solver.subarraysWithXorOptimal(arr, k) << "\n";
    // Expected Output: 4 -> Subarrays: [4, 2], [4, 2, 2, 6, 4], [2, 2, 6], [6]

    return 0;
}