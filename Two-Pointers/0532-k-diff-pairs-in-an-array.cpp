/*
 * Problem: 532. K-diff Pairs in an Array
 * Difficulty: Medium
 * Primary Topic: Two Pointers
 * Approach: Sort array and sweep two pointers skipping duplicate values
 * Time Complexity: O(n log n)
 * Space Complexity: O(log n)
 * Link: https://leetcode.com/problems/k-diff-pairs-in-an-array/
 */

class Solution {
public:
    int findPairs(vector<int>& nums, int k) {
        if (k < 0) return 0;

        sort(nums.begin(), nums.end());

        int i = 0, j = 1, ans = 0;
        int n = nums.size();

        while (j < n) {
            if (i == j) {
                j++;
                continue;
            }

            int diff = nums[j] - nums[i];

            if (diff < k) {
                j++;
            }
            else if (diff > k) {
                i++;
            }
            else {
                ans++;

                int a = nums[i], b = nums[j];

                while (i < n && nums[i] == a) i++;
                while (j < n && nums[j] == b) j++;
            }
        }

        return ans;
    }
};
