/*
 * Problem: 704. Binary Search
 * Difficulty: Easy
 * Primary Topic: Binary Search
 * Approach: Classic iterative binary search
 * Time Complexity: O(log n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/binary-search/
 */

class Solution {
public:
    int search(vector<int>& nums, int target) {
        int left = 0, right = nums.size() - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (nums[mid] == target)
                return mid;
            else if (nums[mid] < target)
                left = mid + 1;
            else
                right = mid - 1;
        }

        return -1;
    }
};
