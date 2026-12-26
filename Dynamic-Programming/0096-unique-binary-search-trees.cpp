/*
 * Problem: 96. Unique Binary Search Trees
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: 1D bottom-up DP computing Catalan numbers
 * Time Complexity: O(n^2)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/unique-binary-search-trees/
 */

class Solution {
public:
    int numTrees(int n) {
        vector<int> dp(n + 1, 0);
        dp[0] = 1;
        dp[1] = 1;

        for (int i = 2; i <= n; i++) {
            for (int j = 1; j <= i; j++) {
                dp[i] += dp[j - 1] * dp[i - j];
            }
        }

        return dp[n];
    }
};
