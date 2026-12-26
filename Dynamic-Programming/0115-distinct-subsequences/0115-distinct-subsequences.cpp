/*
 * Problem: 115. Distinct Subsequences
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Space-optimized 1D DP iterating t backward with unsigned long long
 * Time Complexity: O(m * n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/distinct-subsequences/
 */

class Solution {
public:
    int numDistinct(string s, string t) {
        int m = s.size(), n = t.size();

        vector<unsigned long long> dp(n + 1, 0);
        dp[0] = 1;

        for (int i = 1; i <= m; i++) {
            for (int j = n; j >= 1; j--) {
                if (s[i - 1] == t[j - 1]) {
                    dp[j] += dp[j - 1];
                }
            }
        }

        return dp[n];
    }
};
