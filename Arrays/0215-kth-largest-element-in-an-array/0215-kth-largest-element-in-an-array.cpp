/*
 * Problem: 215. Kth Largest Element in an Array
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Quickselect using STL std::nth_element
 * Time Complexity: O(n) avg, O(n^2) worst
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/kth-largest-element-in-an-array/
 */

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        nth_element(nums.begin(), nums.begin() + k - 1, nums.end(), greater<int>());
        return nums[k - 1];
    }
};
