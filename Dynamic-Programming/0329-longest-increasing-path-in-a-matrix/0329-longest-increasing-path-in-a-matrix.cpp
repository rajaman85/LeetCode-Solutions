/*
 * Problem: 329. Longest Increasing Path in a Matrix
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: DFS with 2D memoization on strictly increasing paths
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/longest-increasing-path-in-a-matrix/
 */

class Solution {
public:
    int m, n;
    vector<vector<int>> dp;
    int dir[5] = {-1, 0, 1, 0, -1};

    int dfs(vector<vector<int>>& matrix, int i, int j) {
        if (dp[i][j]) return dp[i][j];

        dp[i][j] = 1;

        for (int k = 0; k < 4; k++) {
            int x = i + dir[k];
            int y = j + dir[k + 1];

            if (x >= 0 && y >= 0 && x < m && y < n &&
                matrix[x][y] > matrix[i][j]) {
                dp[i][j] = max(dp[i][j], 1 + dfs(matrix, x, y));
            }
        }

        return dp[i][j];
    }

    int longestIncreasingPath(vector<vector<int>>& matrix) {
        m = matrix.size();
        n = matrix[0].size();

        dp.assign(m, vector<int>(n, 0));

        int ans = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                ans = max(ans, dfs(matrix, i, j));
            }
        }

        return ans;
    }
};
