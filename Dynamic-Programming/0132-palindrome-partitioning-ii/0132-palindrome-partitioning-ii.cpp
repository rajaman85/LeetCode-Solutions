/*
 * Problem: 132. Palindrome Partitioning II
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: 2D palindrome table combined with 1D min-cut DP
 * Time Complexity: O(n^2)
 * Space Complexity: O(n^2)
 * Link: https://leetcode.com/problems/palindrome-partitioning-ii/
 */

class Solution {
public:
    int minCut(string s) {
        int n = s.size();

        vector<vector<bool>> pal(n, vector<bool>(n, false));
        vector<int> dp(n + 1, INT_MAX);

        dp[0] = -1;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= i; j++) {
                if (s[j] == s[i] && (i - j <= 2 || pal[j + 1][i - 1])) {
                    pal[j][i] = true;
                    dp[i + 1] = min(dp[i + 1], dp[j] + 1);
                }
            }
        }

        return dp[n];
    }
};
