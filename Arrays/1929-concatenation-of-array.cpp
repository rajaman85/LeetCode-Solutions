/*
 * Problem: 1929. Concatenation of Array
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Approach: Copy vector and append all elements once
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/concatenation-of-array/
 */

class Solution {
public:
    vector<int> getConcatenation(vector<int>& nums) {
        vector<int> ans= nums;
        for(int num :nums){
            ans.push_back(num);
        }
        return ans;
    }
};
