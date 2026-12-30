/*
 * Problem: 3702. Longest Subsequence With Non-Zero Bitwise XOR
 * Difficulty: Medium
 * Primary Topic: Bit Manipulation
 * Language: C++
 * Approach: Compute total XOR and detect any non-zero element; answer is 0, n, or n - 1
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/longest-subsequence-with-non-zero-bitwise-xor/
 */

class Solution {
public:
    int longestSubsequence(vector<int>& nums) {
        int x = 0;
        bool nonZero = false;

        for (int num : nums) {
            x ^= num;
            if (num != 0) nonZero = true;
        }

        if (!nonZero) return 0;
        return x != 0 ? nums.size() : nums.size() - 1;
    }
};
