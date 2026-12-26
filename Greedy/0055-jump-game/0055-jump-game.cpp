/*
 * Problem: 55. Jump Game
 * Difficulty: Medium
 * Primary Topic: Greedy
 * Approach: Single pass maintaining the farthest reachable index
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/jump-game/
 */

class Solution {
public:
    bool canJump(vector<int>& nums) {
        int farthest = 0;

        for (int i = 0; i < nums.size(); i++) {
            if (i > farthest)
                return false;

            farthest = max(farthest, i + nums[i]);

            if (farthest >= nums.size() - 1)
                return true;
        }

        return true;
    }
};
