/*
 * Problem: 174. Dungeon Game
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Space-optimized reverse 1D bottom-up DP from destination
 * Time Complexity: O(m * n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/dungeon-game/
 */

class Solution {
public:
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        int m = dungeon.size();
        int n = dungeon[0].size();

        vector<int> dp(n + 1, INT_MAX);

        dp[n - 1] = 1;

        for (int i = m - 1; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                int need = min(dp[j], dp[j + 1]) - dungeon[i][j];
                dp[j] = max(1, need);
            }
        }

        return dp[0];
    }
};
