/*
 * Problem: 26. Remove Duplicates from Sorted Array
 * Difficulty: Easy
 * Primary Topic: Two Pointers
 * Approach: Slow/fast pointers overwriting duplicates in place
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/remove-duplicates-from-sorted-array/
 */

class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int i = 0;

        for (int j = 1; j < nums.size(); j++) {
            if (nums[j] != nums[i]) {
                i++;
                nums[i] = nums[j];
            }
        }

        return i + 1;
    }
};
