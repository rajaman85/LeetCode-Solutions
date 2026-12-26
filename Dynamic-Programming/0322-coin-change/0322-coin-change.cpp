/*
 * Problem: 322. Coin Change
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Bottom-up unbounded knapsack DP over amounts
 * Time Complexity: O(amount * n)
 * Space Complexity: O(amount)
 * Link: https://leetcode.com/problems/coin-change/
 */

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, amount + 1);
        dp[0] = 0;

        for (int i = 1; i <= amount; i++) {
            for (int coin : coins) {
                if (coin <= i) {
                    dp[i] = min(dp[i], dp[i - coin] + 1);
                }
            }
        }

        return dp[amount] > amount ? -1 : dp[amount];
    }
};
