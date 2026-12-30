/*
 * Problem: 289. Game of Life
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Language: C++
 * Approach: In-place state encoding (-1: live->dead, 2: dead->live) counting 8 neighbors
 * Time Complexity: O(m * n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/game-of-life/
 */

class Solution {
public:
    void gameOfLife(vector<vector<int>>& board) {
        int m = board.size(), n = board[0].size();

        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int live = 0;

                for (int d = 0; d < 8; d++) {
                    int x = i + dx[d], y = j + dy[d];

                    if (x >= 0 && x < m && y >= 0 && y < n)
                        live += abs(board[x][y]) == 1;
                }

                if (board[i][j] == 1 && (live < 2 || live > 3))
                    board[i][j] = -1;

                else if (board[i][j] == 0 && live == 3)
                    board[i][j] = 2;
            }
        }

        for (auto& row : board)
            for (int& cell : row)
                cell = cell > 0;
    }
};
