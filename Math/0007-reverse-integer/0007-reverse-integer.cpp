/*
 * Problem: 7. Reverse Integer
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Extract digits iteratively with 32-bit overflow checks
 * Time Complexity: O(log10 |x|)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/reverse-integer/
 */

class Solution {
public:
    int reverse(int x) {
        int ans = 0;

        while (x != 0) {
            int digit = x % 10;
            x /= 10;

            if (ans > INT_MAX / 10 ||
                (ans == INT_MAX / 10 && digit > 7)) {
                return 0;
            }

            if (ans < INT_MIN / 10 ||
                (ans == INT_MIN / 10 && digit < -8)) {
                return 0;
            }

            ans = ans * 10 + digit;
        }

        return ans;
    }
};
