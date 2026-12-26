/*
 * Problem: 561. Array Partition
 * Difficulty: Easy
 * Primary Topic: Greedy
 * Approach: Sort array and sum elements at even indices
 * Time Complexity: O(n log n)
 * Space Complexity: O(log n)
 * Link: https://leetcode.com/problems/array-partition/
 */

class Solution {
public:
    int arrayPairSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int sum=0;
        for(int i=0;i<nums.size();i+=2) sum += nums[i];
        return sum;
    }
};
