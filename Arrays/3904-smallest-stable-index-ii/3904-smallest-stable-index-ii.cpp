/*
 * Problem: 3904. Smallest Stable Index II
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Language: C++
 * Approach: Precompute suffix minimums, scan left-to-right maintaining prefixMax until prefixMax - suffix[i] <= k
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/smallest-stable-index-ii/
 */

class Solution {
public:
    int firstStableIndex(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> suffix(n);

        suffix[n - 1] = nums[n - 1];

        for (int i = n - 2; i >= 0; i--) {
            suffix[i] = min(nums[i], suffix[i + 1]);
        }

        int prefixMax = 0;

        for (int i = 0; i < n; i++) {
            prefixMax = max(prefixMax, nums[i]);

            if (prefixMax - suffix[i] <= k)
                return i;
        }

        return -1;
    }
};
