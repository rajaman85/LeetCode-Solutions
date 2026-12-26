/*
 * Problem: 52. N-Queens II
 * Difficulty: Hard
 * Primary Topic: Backtracking
 * Approach: Row-by-row backtracking counting valid placements with diagonal arrays
 * Time Complexity: O(n!)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/n-queens-ii/
 */

class Solution {
public:
    int ans = 0;

    void solve(int row, int n, vector<int>& col,
               vector<int>& diag1, vector<int>& diag2) {

        if (row == n) {
            ans++;
            return;
        }

        for (int c = 0; c < n; c++) {
            int d1 = row - c + n - 1;
            int d2 = row + c;

            if (col[c] || diag1[d1] || diag2[d2]) {
                continue;
            }

            col[c] = diag1[d1] = diag2[d2] = 1;

            solve(row + 1, n, col, diag1, diag2);

            col[c] = diag1[d1] = diag2[d2] = 0;
        }
    }

    int totalNQueens(int n) {
        ans = 0;

        vector<int> col(n, 0);
        vector<int> diag1(2 * n - 1, 0);
        vector<int> diag2(2 * n - 1, 0);

        solve(0, n, col, diag1, diag2);

        return ans;
    }
};
