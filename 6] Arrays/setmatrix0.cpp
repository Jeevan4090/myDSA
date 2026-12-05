#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <climits>
using namespace std;

class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();

        /* ============================================================================
         * APPROACH 1: BRUTE FORCE (Marker Values - Only works if values have a safe range)
         * ============================================================================
         * Intuition:
         * Traverse the matrix. Whenever we find a 0, mark all non-zero elements in its
         * entire row and column with a placeholder (e.g., -1e9 or a special flag) so we
         * don't confuse newly created 0s with original 0s. Finally, convert all
         * placeholders to 0.
         *
         * Complexity:
         * - Time:  O((m * n) * (m + n)) + O(m * n) -> ~O(n^3) in worst case.
         * - Space: O(1) -> No extra data structures, but fails if all int values can appear.
         * ----------------------------------------------------------------------------
         * Code:
         * int MARKER = -1e9 + 7; // Assumes this value never appears in input
         * for (int i = 0; i < m; ++i) {
         *     for (int j = 0; j < n; ++j) {
         *         if (matrix[i][j] == 0) {
         *             for (int col = 0; col < n; ++col)
         *                 if (matrix[i][col] != 0) matrix[i][col] = MARKER;
         *             for (int row = 0; row < m; ++row)
         *                 if (matrix[row][j] != 0) matrix[row][j] = MARKER;
         *         }
         *     }
         * }
         * for (int i = 0; i < m; ++i)
         *     for (int j = 0; j < n; ++j)
         *         if (matrix[i][j] == MARKER) matrix[i][j] = 0;
         * ============================================================================ */


        /* ============================================================================
         * APPROACH 2: BETTER (Using Two Auxiliary Arrays)
         * ============================================================================
         * Intuition:
         * Instead of modifying the grid immediately, keep two boolean/int tracking arrays:
         * `row[m]` and `col[n]`.
         * Pass 1: If matrix[i][j] == 0, mark row[i] = 1 and col[j] = 1.
         * Pass 2: For every cell (i, j), if row[i] == 1 OR col[j] == 1, set matrix[i][j] = 0.
         *
         * Complexity:
         * - Time:  O(2 * m * n) -> O(m * n)
         * - Space: O(m + n)     -> Two extra arrays of size m and n.
         * ----------------------------------------------------------------------------
         * Code:
         * vector<int> row(m, 0), col(n, 0);
         * for (int i = 0; i < m; ++i) {
         *     for (int j = 0; j < n; ++j) {
         *         if (matrix[i][j] == 0) {
         *             row[i] = 1;
         *             col[j] = 1;
         *         }
         *     }
         * }
         * for (int i = 0; i < m; ++i) {
         *     for (int j = 0; j < n; ++j) {
         *         if (row[i] == 1 || col[j] == 1) {
         *             matrix[i][j] = 0;
         *         }
         *     }
         * }
         * ============================================================================ */


        /* ============================================================================
         * APPROACH 3: OPTIMAL (In-Place using 1st Row & 1st Column as Markers)
         * ============================================================================
         * Intuition:
         * Eliminate the extra O(m + n) arrays by using:
         * - matrix[i][0] (1st column) to track whether row `i` should be zeroed.
         * - matrix[0][j] (1st row)    to track whether col `j` should be zeroed.
         *
         * Edge Case (Overlap at matrix[0][0]):
         * matrix[0][0] belongs to both the 1st row and 1st column. Use matrix[0][0] for
         * row 0, and introduce a single extra variable `col0 = 1` for column 0.
         *
         * Complexity:
         * - Time:  O(2 * m * n) -> O(m * n)
         * - Space: O(1)         -> Strictly in-place (only 1 extra variable `col0`).
         * ============================================================================ */

        int col0 = 1;

        // Step 1: Traverse matrix and mark 1st row & 1st col
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (matrix[i][j] == 0) {
                    matrix[i][0] = 0;          // Mark i-th row
                    if (j != 0)
                        matrix[0][j] = 0;      // Mark j-th col
                    else
                        col0 = 0;              // Mark 0-th col separately
                }
            }
        }

        // Step 2: Fill zeros for inner matrix (1 to m-1, 1 to n-1) using markers
        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                if (matrix[i][j] != 0) {
                    if (matrix[i][0] == 0 || matrix[0][j] == 0) {
                        matrix[i][j] = 0;
                    }
                }
            }
        }

        // Step 3: Handle the 1st row first (depends on matrix[0][0])
        if (matrix[0][0] == 0) {
            for (int j = 0; j < n; ++j) {
                matrix[0][j] = 0;
            }
        }

        // Step 4: Handle the 1st column last (depends on col0)
        if (col0 == 0) {
            for (int i = 0; i < m; ++i) {
                matrix[i][0] = 0;
            }
        }
    }
};