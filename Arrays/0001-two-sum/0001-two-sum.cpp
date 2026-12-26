/*
 * Problem: 1. Two Sum
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Approach: Brute force nested loop checking all pairs
 * Time Complexity: O(n^2)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/two-sum/
 */

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        int n = nums.size();
        for(int i=0;i<n-1 ;i++){
            for(int j=i+1; j<n;j++){
                if(nums[i]+nums[j]==target){
                    return {i,j};
                }
            }
        }
        return {};
    }
};
