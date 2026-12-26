/*
 * Problem: 343. Integer Break
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Greedy factorization splitting n into factors of 3
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/integer-break/
 */

class Solution {
public:
    int integerBreak(int n) {
        if (n <= 3) return n - 1;

        int ans = 1;

        while (n > 4) {
            ans *= 3;
            n -= 3;
        }

        return ans * n;
    }
};
