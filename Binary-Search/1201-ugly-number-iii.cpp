/*
 * Problem: 1201. Ugly Number III
 * Difficulty: Medium
 * Primary Topic: Binary Search
 * Approach: Binary search on answer with inclusion-exclusion using __int128 LCM
 * Time Complexity: O(log M)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/ugly-number-iii/
 */

class Solution {
public:
    long long lcm(long long a, long long b) {
        return (__int128)a / gcd(a, b) * b;
    }

    long long gcd(long long a, long long b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(a, b);
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);
        __int128 abc = (__int128)ab / gcd(ab, c) * c;

        long long low = 1, high = 2000000000LL;

        while (low < high) {
            long long mid = low + (high - low) / 2;

            long long count = mid / a + mid / b + mid / c
                            - mid / ab - mid / bc - mid / ac
                            + (long long)(mid / abc);

            if (count >= n)
                high = mid;
            else
                low = mid + 1;
        }

        return low;
    }
};
