/*
 * Problem: 162. Find Peak Element
 * Difficulty: Medium
 * Primary Topic: Binary Search
 * Approach: Binary search ascending toward peak neighbor
 * Time Complexity: O(log n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-peak-element/
 */

class Solution {
public:
    int findPeakElement(vector<int>& nums) {
        int left = 0, right = nums.size() - 1;

        while (left < right) {
            int mid = left + (right - left) / 2;

            if (nums[mid] > nums[mid + 1])
                right = mid;
            else
                left = mid + 1;
        }

        return left;
    }
};
