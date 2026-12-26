/*
 * Problem: 698. Partition to K Equal Sum Subsets
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Sort descending and backtrack filling k equal-sum buckets
 * Time Complexity: O(k^n)
 * Space Complexity: O(n + k)
 * Link: https://leetcode.com/problems/partition-to-k-equal-sum-subsets/
 */

class Solution {
public:
    bool solve(vector<int>& nums, vector<int>& buckets, int index, int target) {
        if (index == nums.size())
            return true;

        for (int i = 0; i < buckets.size(); i++) {
            if (buckets[i] + nums[index] <= target) {
                buckets[i] += nums[index];

                if (solve(nums, buckets, index + 1, target))
                    return true;

                buckets[i] -= nums[index];
            }

            if (buckets[i] == 0)
                break;
        }

        return false;
    }

    bool canPartitionKSubsets(vector<int>& nums, int k) {
        int sum = 0;

        for (int x : nums)
            sum += x;

        if (sum % k != 0)
            return false;

        int target = sum / k;

        sort(nums.rbegin(), nums.rend());

        if (nums[0] > target)
            return false;

        vector<int> buckets(k, 0);

        return solve(nums, buckets, 0, target);
    }
};
