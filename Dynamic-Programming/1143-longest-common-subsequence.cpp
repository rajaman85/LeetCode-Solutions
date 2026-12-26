/*
 * Problem: 1143. Longest Common Subsequence
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Space-optimized 1D bottom-up LCS DP
 * Time Complexity: O(m * n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/longest-common-subsequence/
 */

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m = text1.size(), n = text2.size();

        vector<int> dp(n + 1, 0);

        for (int i = 1; i <= m; i++) {
            int prev = 0;

            for (int j = 1; j <= n; j++) {
                int temp = dp[j];

                if (text1[i - 1] == text2[j - 1])
                    dp[j] = prev + 1;
                else
                    dp[j] = max(dp[j], dp[j - 1]);

                prev = temp;
            }
        }

        return dp[n];
    }
};
