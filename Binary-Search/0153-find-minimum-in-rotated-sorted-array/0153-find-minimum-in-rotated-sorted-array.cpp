/*
 * Problem: 153. Find Minimum in Rotated Sorted Array
 * Difficulty: Medium
 * Primary Topic: Binary Search
 * Approach: Binary search comparing mid with right boundary
 * Time Complexity: O(log n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/
 */

class Solution {
public:
    int findMin(vector<int>& nums) {
        int left=0, right= nums.size()-1;

        while (left<right){
            int mid= left + (right-left)/2;

            if (nums[mid]>nums[right])
                left= mid+1;
            else
                right= mid;
        }

        return nums[left];
    }
};
