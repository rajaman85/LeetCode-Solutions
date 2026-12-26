/*
 * Problem: 1470. Shuffle the Array
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Approach: Single pass interleaving first and second halves
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/shuffle-the-array/
 */

class Solution {
public:
    vector<int> shuffle(vector<int>& nums, int n) {
        vector<int>ans;
        for(int i=0;i<n;i++){
            ans.push_back(nums[i]);
            ans.push_back(nums[n+i]);
        }
        return ans;
    }
};
