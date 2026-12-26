/*
 * Problem: 50. Pow(x, n)
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Iterative binary exponentiation using long long exponent
 * Time Complexity: O(log |n|)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/powx-n/
 */

class Solution {
public:
    double myPow(double x, int n) {
        if (n == 0 || x == 1.0) return 1.0;
        if (x == 0.0) return 0.0;
        if (x == -1.0) return (n & 1) ? -1.0 : 1.0;

        long long power = n;
        if (power < 0) {
            power = -power;
        }

        double ans = 1.0;
        while (power > 0) {
            if (power & 1) {
                ans *= x;
            }
            if (power > 1) {
                x *= x;
            }
            power >>= 1;
        }

        return (n < 0) ? (1.0 / ans) : ans;
    }
};
