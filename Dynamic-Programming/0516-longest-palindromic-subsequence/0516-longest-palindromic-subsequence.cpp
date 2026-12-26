/*
 * Problem: 516. Longest Palindromic Subsequence
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Space-optimized 1D bottom-up interval DP
 * Time Complexity: O(n^2)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/longest-palindromic-subsequence/
 */

class Solution {
public:
    int longestPalindromeSubseq(string s) {
        int n = s.size();
        vector<int> dp(n, 1);

        for (int i = n - 2; i >= 0; i--) {
            int prev = 0;
            for (int j = i + 1; j < n; j++) {
                int temp = dp[j];

                if (s[i] == s[j])
                    dp[j] = prev + 2;
                else
                    dp[j] = max(dp[j], dp[j - 1]);

                prev = temp;
            }
        }

        return dp[n - 1];
    }
};
