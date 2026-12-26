/*
 * Problem: 474. Ones and Zeroes
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: 2D 0/1 knapsack DP over zero and one budgets
 * Time Complexity: O(len * m * n)
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/ones-and-zeroes/
 */

class Solution {
public:
    int findMaxForm(vector<string>& strs, int m, int n) {
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

        for (string s : strs) {
            int zeros = 0, ones = 0;

            for (char c : s) {
                if (c == '0') zeros++;
                else ones++;
            }

            for (int i = m; i >= zeros; i--) {
                for (int j = n; j >= ones; j--) {
                    dp[i][j] = max(dp[i][j],
                                   1 + dp[i - zeros][j - ones]);
                }
            }
        }

        return dp[m][n];
    }
};
