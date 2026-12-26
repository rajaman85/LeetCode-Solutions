/*
 * Problem: 89. Gray Code
 * Difficulty: Medium
 * Primary Topic: Bit Manipulation
 * Approach: Generate reflected binary sequence using i ^ (i >> 1)
 * Time Complexity: O(2^n)
 * Space Complexity: O(2^n)
 * Link: https://leetcode.com/problems/gray-code/
 */

class Solution {
public:
    vector<int> grayCode(int n) {
        vector<int> ans;

        for (int i = 0; i < (1 << n); i++) {
            ans.push_back(i ^ (i >> 1));
        }

        return ans;
    }
};
