/*
 * Problem: 53. Maximum Subarray
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Kadane's algorithm resetting running sum when negative
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/maximum-subarray/
 */

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int sum = 0;
        int maxi = nums[0];

        for (int i = 0; i < nums.size(); i++) {
            sum += nums[i];

            maxi = max(maxi, sum);

            if (sum < 0)
                sum = 0;
        }

        return maxi;
    }
};
