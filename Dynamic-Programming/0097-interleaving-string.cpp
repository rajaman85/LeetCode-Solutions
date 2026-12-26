/*
 * Problem: 97. Interleaving String
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Space-optimized 1D bottom-up DP over prefixes
 * Time Complexity: O(m * n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/interleaving-string/
 */

class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int m = s1.size(), n = s2.size();

        if (m + n != s3.size()) return false;

        vector<bool> dp(n + 1, false);
        dp[0] = true;

        for (int j = 1; j <= n; j++) {
            dp[j] = dp[j - 1] && s2[j - 1] == s3[j - 1];
        }

        for (int i = 1; i <= m; i++) {
            dp[0] = dp[0] && s1[i - 1] == s3[i - 1];

            for (int j = 1; j <= n; j++) {
                int k = i + j - 1;

                dp[j] = (dp[j] && s1[i - 1] == s3[k]) ||
                        (dp[j - 1] && s2[j - 1] == s3[k]);
            }
        }

        return dp[n];
    }
};
