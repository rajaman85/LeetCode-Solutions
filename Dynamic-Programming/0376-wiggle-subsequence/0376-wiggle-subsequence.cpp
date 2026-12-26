/*
 * Problem: 376. Wiggle Subsequence
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Track longest alternating up/down subsequence lengths in one pass
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/wiggle-subsequence/
 */

class Solution {
public:
    int wiggleMaxLength(vector<int>& nums) {
        int n = nums.size();

        if (n == 0) return 0;

        int up = 1, down = 1;

        for (int i = 1; i < n; i++) {
            if (nums[i] > nums[i - 1]) {
                up = down + 1;
            }
            else if (nums[i] < nums[i - 1]) {
                down = up + 1;
            }
        }

        return max(up, down);
    }
};
