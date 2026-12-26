/*
 * Problem: 371. Sum of Two Integers
 * Difficulty: Medium
 * Primary Topic: Bit Manipulation
 * Approach: Iterative XOR sum and unsigned left-shifted AND carry
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/sum-of-two-integers/
 */

class Solution {
public:
    int getSum(int a, int b) {
        while (b != 0) {
            unsigned int carry = (unsigned int)(a & b) << 1;
            a = a ^ b;
            b = carry;
        }

        return a;
    }
};
