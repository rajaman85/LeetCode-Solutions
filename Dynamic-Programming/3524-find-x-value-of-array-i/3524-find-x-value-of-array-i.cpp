/*
 * Problem: 3524. Find X Value of Array I
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Language: C++
 * Approach: 1D rolling DP counting subarray products modulo k ending at each index
 * Time Complexity: O(n * k)
 * Space Complexity: O(k)
 * Link: https://leetcode.com/problems/find-x-value-of-array-i/
 */

class Solution {
public:
    vector<long long> resultArray(vector<int>& nums, int k) {
        vector<long long> ans(k, 0), dp(k, 0);

        for (int num : nums) {
            vector<long long> next(k, 0);

            int x = num % k;

            next[x]++;

            for (int r = 0; r < k; r++) {
                next[(r * x) % k] += dp[r];
            }

            for (int r = 0; r < k; r++) {
                ans[r] += next[r];
            }

            dp = next;
        }

        return ans;
    }
};
