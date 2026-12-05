#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <climits>
using namespace std;

class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();

        /* ============================================================================
         * APPROACH 1: SIMULATION WITH VISITED MATRIX
         * ============================================================================
         * Intuition:
         * Simulate a pointer walking right -> down -> left -> up. Keep a `visited[m][n]`
         * boolean matrix and direction arrays `dr = {0, 1, 0, -1}`, `dc = {1, 0, -1, 0}`.
         * Whenever the next step goes out of bounds or hits an already visited cell,
         * turn 90 degrees clockwise: `dir = (dir + 1) % 4`.
         *
         * Complexity:
         * - Time:  O(m * n) -> Every cell is visited once.
         * - Space: O(m * n) -> Auxiliary visited grid (excluding output vector).
         * ----------------------------------------------------------------------------
         * Code:
         * vector<int> ans;
         * vector<vector<bool>> vis(m, vector<bool>(n, false));
         * int dr[] = {0, 1, 0, -1}, dc[] = {1, 0, -1, 0};
         * int r = 0, c = 0, dir = 0;
         *
         * for (int i = 0; i < m * n; ++i) {
         *     ans.push_back(matrix[r][c]);
         *     vis[r][c] = true;
         *     int nr = r + dr[dir], nc = c + dc[dir];
         *     if (nr < 0 || nr >= m || nc < 0 || nc >= n || vis[nr][nc]) {
         *         dir = (dir + 1) % 4;
         *         nr = r + dr[dir];
         *         nc = c + dc[dir];
         *     }
         *     r = nr; c = nc;
         * }
         * return ans;
         * ============================================================================ */


        /* ============================================================================
         * APPROACH 2: OPTIMAL (Four-Boundary Layer Shrinking)
         * ============================================================================
         * Intuition:
         * Maintain 4 boundaries: `top`, `bottom`, `left`, `right`.
         * Peel the outer layer in 4 straight passes and shrink the boundary after each:
         * 1. Left -> Right along `top`, then `top++`
         * 2. Top -> Bottom along `right`, then `right--`
         * 3. Right -> Left along `bottom`, then `bottom--` (check `top <= bottom`)
         * 4. Bottom -> Top along `left`, then `left++`    (check `left <= right`)
         *
         * Edge Case (Single Row or Single Column left):
         * Passes 1 & 2 modify `top` and `right`. Without `if (top <= bottom)` and
         * `if (left <= right)` before Passes 3 & 4, a single remaining row/col
         * would be traversed twice in reverse!
         *
         * Complexity:
         * - Time:  O(m * n) -> Each of the m * n elements is pushed once.
         * - Space: O(1)     -> Strictly O(1) auxiliary space (excluding output array).
         * ============================================================================ */

        vector<int> ans;
        ans.reserve(m * n);

        int top = 0, bottom = m - 1;
        int left = 0, right = n - 1;

        while (top <= bottom && left <= right) {
            // 1. Traverse Top Row (Left -> Right)
            for (int col = left; col <= right; ++col) {
                ans.push_back(matrix[top][col]);
            }
            top++;

            // 2. Traverse Right Column (Top -> Bottom)
            for (int row = top; row <= bottom; ++row) {
                ans.push_back(matrix[row][right]);
            }
            right--;

            // 3. Traverse Bottom Row (Right -> Left) - only if a row still remains
            if (top <= bottom) {
                for (int col = right; col >= left; --col) {
                    ans.push_back(matrix[bottom][col]);
                }
                bottom--;
            }

            // 4. Traverse Left Column (Bottom -> Top) - only if a column still remains
            if (left <= right) {
                for (int row = bottom; row >= top; --row) {
                    ans.push_back(matrix[row][left]);
                }
                left++;
            }
        }

        return ans;
    }
};