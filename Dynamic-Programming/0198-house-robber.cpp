/*
 * Problem: 198. House Robber
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Constant-space rolling DP tracking previous two states
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/house-robber/
 */

class Solution {
public:
    int rob(vector<int>& nums) {
        int prev2 = 0, prev1 = 0;

        for (int money : nums) {
            int curr = max(prev1, prev2 + money);
            prev2 = prev1;
            prev1 = curr;
        }

        return prev1;
    }
};
