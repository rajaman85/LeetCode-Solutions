/*
 * Problem: 518. Coin Change II
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: GCD divisibility check plus 1D unbounded knapsack DP
 * Time Complexity: O(amount * n)
 * Space Complexity: O(amount)
 * Link: https://leetcode.com/problems/coin-change-ii/
 */

#include <vector>
#include <numeric>

using namespace std;

class Solution {
public:
    int change(int amount, vector<int>& coins) {
        if (amount == 0) return 1;

        int g = 0;
        for (int coin : coins) {
            g = gcd(g, coin);
        }
        if (amount % g != 0) return 0;

        vector<unsigned long long> dp(amount + 1, 0);
        dp[0] = 1;

        for (int coin : coins) {
            for (int i = coin; i <= amount; i++) {
                dp[i] += dp[i - coin];
            }
        }

        return static_cast<int>(dp[amount]);
    }
};
