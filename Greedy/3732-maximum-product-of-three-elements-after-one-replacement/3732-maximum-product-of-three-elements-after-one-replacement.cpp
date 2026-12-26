/*
 * Problem: 3732. Maximum Product of Three Elements After One Replacement
 * Difficulty: Medium
 * Primary Topic: Greedy
 * Approach: Track two largest absolute values and multiply by 100000
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/
 */

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long first = 0, second = 0;

        for (int x : nums) {
            long long val = abs((long long)x);

            if (val >= first) {
                second = first;
                first = val;
            }
            else if (val > second) {
                second = val;
            }
        }

        return first * second * 100000;
    }
};
