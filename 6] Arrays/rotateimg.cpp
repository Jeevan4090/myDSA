#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <climits>
using namespace std;
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = matrix.size();

        /* ============================================================================
         * APPROACH 1: BRUTE FORCE (Using an Extra Matrix)
         * ============================================================================
         * Intuition:
         * When rotating 90 degrees clockwise, the first row becomes the last column,
         * the second row becomes the second-last column, and so on.
         * Formula: rotated[j][n - 1 - i] = matrix[i][j]
         *
         * Complexity:
         * - Time:  O(n^2) -> We traverse every cell in the n x n grid twice.
         * - Space: O(n^2) -> Requires an auxiliary n x n matrix (violates in-place).
         * ----------------------------------------------------------------------------
         * Code:
         * vector<vector<int>> rotated(n, vector<int>(n));
         * for (int i = 0; i < n; ++i) {
         *     for (int j = 0; j < n; ++j) {
         *         rotated[j][n - 1 - i] = matrix[i][j];
         *     }
         * }
         * matrix = rotated;
         * ============================================================================ */


        /* ============================================================================
         * APPROACH 2: OPTIMAL (In-Place Transpose + Row Reverse)
         * ============================================================================
         * Intuition:
         * Any 90-degree clockwise rotation can be decomposed into two reflections:
         * 1. Transpose across the main diagonal: (i, j) -> (j, i)
         * 2. Reverse each row horizontally:      (j, i) -> (j, n - 1 - i)
         * Combining both steps yields (i, j) -> (j, n - 1 - i), matching the formula!
         *
         * Complexity:
         * - Time:  O(n^2) -> Transpose takes n*(n-1)/2 swaps; reverse takes n*(n/2) swaps.
         * - Space: O(1)   -> Done strictly in-place with zero extra memory.
         * ============================================================================ */

        // Step 1: Transpose the matrix (only iterate upper triangle j > i to avoid double-swapping)
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                swap(matrix[i][j], matrix[j][i]);
            }
        }

        // Step 2: Reverse every row
        for (int i = 0; i < n; ++i) {
            reverse(matrix[i].begin(), matrix[i].end());
        }
    }
};