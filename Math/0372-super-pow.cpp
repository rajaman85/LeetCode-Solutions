/*
 * Problem: 372. Super Pow
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Recursive divide-and-conquer modular exponentiation (mod 1337)
 * Time Complexity: O(len(b))
 * Space Complexity: O(len(b))
 * Link: https://leetcode.com/problems/super-pow/
 */

class Solution {
public:
    int mod = 1337;

    int power(int a, int b) {
        int ans = 1;
        a %= mod;

        while (b > 0) {
            if (b & 1)
                ans = ans * a % mod;

            a = a * a % mod;
            b >>= 1;
        }

        return ans;
    }

    int superPow(int a, vector<int>& b) {
        if (b.empty()) return 1;

        int last = b.back();
        b.pop_back();

        return power(superPow(a, b), 10) * power(a, last) % mod;
    }
};
