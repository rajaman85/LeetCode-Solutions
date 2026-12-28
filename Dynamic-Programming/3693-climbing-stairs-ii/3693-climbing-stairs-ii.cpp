/*
 * Problem: 3693. Climbing Stairs II
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Language: C++
 * Approach: 1D bottom-up DP checking 1, 2, or 3 step jumps with cost[i-1] + j^2
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/climbing-stairs-ii/
 */

class Solution {
public:
    int climbStairs(int n, vector<int>& costs) {
        vector<int> dp(n + 1, INT_MAX);
        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= 3; j++) {
                if (i - j >= 0) {
                    int cost = dp[i - j] + costs[i - 1] + j * j;
                    dp[i] = min(dp[i], cost);
                }
            }
        }

        return dp[n];
    }
};
