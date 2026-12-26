/*
 * Problem: 136. Single Number
 * Difficulty: Easy
 * Primary Topic: Bit Manipulation
 * Approach: XOR all elements so duplicates cancel out
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/single-number/
 */

class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ans = 0;

        for (int num : nums) {
            ans ^= num;
        }

        return ans;
    }
};
