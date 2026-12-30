/*
 * Problem: 2091. Removing Minimum and Maximum From Array
 * Difficulty: Medium
 * Primary Topic: Greedy
 * Language: C++
 * Approach: Find min/max indices and take minimum of both-left, both-right, or split removals
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/removing-minimum-and-maximum-from-array/
 */

class Solution {
public:
    int minimumDeletions(vector<int>& nums) {
        int n = nums.size();
        int mn = 0, mx = 0;

        for (int i = 1; i < n; i++) {
            if (nums[i] < nums[mn]) mn = i;
            if (nums[i] > nums[mx]) mx = i;
        }

        int left = min(mn, mx);
        int right = max(mn, mx);

        int a = right + 1;
        int b = n - left;
        int c = left + 1 + n - right;

        return min({a, b, c});
    }
};
