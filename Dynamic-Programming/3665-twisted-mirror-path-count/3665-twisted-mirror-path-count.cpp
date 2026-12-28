/*
 * Problem: 3665. Twisted Mirror Path Count
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Language: C++
 * Approach: 3D DP tracking incoming direction (right=0, down=1) with mirror reflection transitions mod 1e9+7
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/twisted-mirror-path-count/
 */

class Solution {
public:
    int uniquePaths(vector<vector<int>>& grid) {
        const int MOD = 1e9 + 7;

        int m = grid.size();
        int n = grid[0].size();

        vector<vector<vector<int>>> dp(
            m + 1, vector<vector<int>>(n + 1, vector<int>(2, 0))
        );

        dp[0][0][0] = 1;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int right = dp[i][j][0];
                int down = dp[i][j][1];

                if (grid[i][j] == 0) {
                    int total = (right + down) % MOD;

                    dp[i][j + 1][0] = (dp[i][j + 1][0] + total) % MOD;
                    dp[i + 1][j][1] = (dp[i + 1][j][1] + total) % MOD;
                }
                else {
                    dp[i + 1][j][1] = (dp[i + 1][j][1] + right) % MOD;
                    dp[i][j + 1][0] = (dp[i][j + 1][0] + down) % MOD;
                }
            }
        }

        return (dp[m - 1][n - 1][0] + dp[m - 1][n - 1][1]) % MOD;
    }
};
