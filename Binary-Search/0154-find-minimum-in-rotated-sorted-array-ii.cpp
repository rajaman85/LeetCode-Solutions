/*
 * Problem: 154. Find Minimum in Rotated Sorted Array II
 * Difficulty: Hard
 * Primary Topic: Binary Search
 * Approach: Binary search shrinking right pointer when nums[mid] == nums[right]
 * Time Complexity: O(log n) avg, O(n) worst
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-minimum-in-rotated-sorted-array-ii/
 */

class Solution {
public:
    int findMin(vector<int>& nums) {
        int left = 0, right = nums.size() - 1;

        while (left < right) {
            int mid = left + (right - left) / 2;

            if (nums[mid] < nums[right]) {
                right = mid;
            }
            else if (nums[mid] > nums[right]) {
                left = mid + 1;
            }
            else {
                right--;
            }
        }

        return nums[left];
    }
};
