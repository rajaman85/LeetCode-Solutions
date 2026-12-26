/*
 * Problem: 2256. Minimum Average Difference
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Prefix sum scan comparing left and right integer averages
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/minimum-average-difference/
 */

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long total = 0, prefix = 0;

        for (int x : nums) {
            total += x;
        }

        long long mini = LLONG_MAX;
        int ans = 0;
        int n = nums.size();

        for (int i = 0; i < n; i++) {
            prefix += nums[i];

            long long left = prefix / (i + 1);
            long long right = (i == n - 1) ? 0 : (total - prefix) / (n - i - 1);

            long long diff = abs(left - right);

            if (diff < mini) {
                mini = diff;
                ans = i;
            }
        }

        return ans;
    }
};
