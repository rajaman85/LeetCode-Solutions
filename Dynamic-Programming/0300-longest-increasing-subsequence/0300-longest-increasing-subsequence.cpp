/*
 * Problem: 300. Longest Increasing Subsequence
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Patience sorting tails array with binary search (lower_bound)
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/longest-increasing-subsequence/
 */

class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        vector<int> dp;

        for (int num : nums) {
            auto it = lower_bound(dp.begin(), dp.end(), num);

            if (it == dp.end())
                dp.push_back(num);
            else
                *it = num;
        }

        return dp.size();
    }
};
