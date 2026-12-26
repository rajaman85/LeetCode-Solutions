/*
 * Problem: 137. Single Number II
 * Difficulty: Medium
 * Primary Topic: Bit Manipulation
 * Approach: Count set bits at each of 32 positions modulo 3
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/single-number-ii/
 */

class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ans = 0;

        for (int i = 0; i < 32; i++) {
            int count = 0;

            for (int num : nums) {
                if ((num >> i) & 1)
                    count++;
            }

            if (count % 3)
                ans |= (1u << i);
        }

        return ans;
    }
};
