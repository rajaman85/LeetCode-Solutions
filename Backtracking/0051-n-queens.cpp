/*
 * Problem: 51. N-Queens
 * Difficulty: Hard
 * Primary Topic: Backtracking
 * Approach: Row-by-row backtracking with column and diagonal arrays
 * Time Complexity: O(n!)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/n-queens/
 */

class Solution {
public:
    vector<vector<string>> ans;

    void solve(int row, int n, vector<string>& board,
               vector<int>& col, vector<int>& diag1,
               vector<int>& diag2) {

        if (row == n) {
            ans.push_back(board);
            return;
        }

        for (int c = 0; c < n; c++) {
            int d1 = row - c + n - 1;
            int d2 = row + c;

            if (col[c] || diag1[d1] || diag2[d2]) {
                continue;
            }

            board[row][c] = 'Q';
            col[c] = diag1[d1] = diag2[d2] = 1;

            solve(row + 1, n, board, col, diag1, diag2);

            board[row][c] = '.';
            col[c] = diag1[d1] = diag2[d2] = 0;
        }
    }

    vector<vector<string>> solveNQueens(int n) {
        ans.clear();

        vector<string> board(n, string(n, '.'));
        vector<int> col(n, 0);
        vector<int> diag1(2 * n - 1, 0);
        vector<int> diag2(2 * n - 1, 0);

        solve(0, n, board, col, diag1, diag2);

        return ans;
    }
};
