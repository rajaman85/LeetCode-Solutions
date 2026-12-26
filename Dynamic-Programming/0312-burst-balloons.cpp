/*
 * Problem: 312. Burst Balloons
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Bottom-up interval DP choosing last balloon to burst
 * Time Complexity: O(n^3)
 * Space Complexity: O(n^2)
 * Link: https://leetcode.com/problems/burst-balloons/
 */

class Solution {
public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        nums.insert(nums.begin(), 1);
        nums.push_back(1);

        vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));

        for (int len = 1; len <= n; len++) {
            for (int left = 1; left <= n - len + 1; left++) {
                int right = left + len - 1;

                for (int k = left; k <= right; k++) {
                    int coins = nums[left - 1] * nums[k] * nums[right + 1]
                              + dp[left][k - 1]
                              + dp[k + 1][right];

                    dp[left][right] = max(dp[left][right], coins);
                }
            }
        }

        return dp[1][n];
    }
};
