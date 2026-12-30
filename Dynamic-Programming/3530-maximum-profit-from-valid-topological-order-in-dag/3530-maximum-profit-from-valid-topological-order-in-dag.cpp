/*
 * Problem: 3530. Maximum Profit from Valid Topological Order in DAG
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Language: C++
 * Approach: Bitmask DP with precomputed prerequisite masks need[v] and 1-based position = popcount(mask) + 1
 * Time Complexity: O(n * 2^n)
 * Space Complexity: O(2^n)
 * Link: https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/
 */

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        int total = 1 << n;

        vector<int> need(n, 0);

        for (auto& e : edges) {
            need[e[1]] |= (1 << e[0]);
        }

        vector<int> dp(total, -1);
        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {
            if (dp[mask] == -1) continue;

            int pos = __builtin_popcount((unsigned int)mask) + 1;

            for (int i = 0; i < n; i++) {
                if (mask & (1 << i)) continue;

                if ((mask & need[i]) == need[i]) {
                    int newMask = mask | (1 << i);

                    dp[newMask] = max(
                        dp[newMask],
                        dp[mask] + score[i] * pos
                    );
                }
            }
        }

        return dp[total - 1];
    }
};
