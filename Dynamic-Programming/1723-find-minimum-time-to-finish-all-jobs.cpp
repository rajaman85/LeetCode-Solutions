/*
 * Problem: 1723. Find Minimum Time to Finish All Jobs
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Bitmask DP enumerating submasks for k workers
 * Time Complexity: O(k * 3^n)
 * Space Complexity: O(k * 2^n)
 * Link: https://leetcode.com/problems/find-minimum-time-to-finish-all-jobs/
 */

class Solution {
public:
    int minimumTimeRequired(vector<int>& jobs, int k) {
        const int n = jobs.size();

        vector<int> sums(1<<n);
        for (int b = 0; b < (1<<n); ++b) {
            for (int i = 0; i < n; ++i) {
                if ((1<<i) & b) sums[b] += jobs[i];
            }
        }

        vector<vector<int>> dp(k+1, vector<int>(1<<n));
        for (int b = 0; b < (1<<n); ++b) dp[1][b] = sums[b];
        for (int i = 2; i <= k; ++i) {
            for (int b = 1; b < (1<<n); ++b) {
                dp[i][b] = dp[i-1][b];
                for (int tb = b; tb; tb = (tb-1)&b) {
                    dp[i][b] = min(dp[i][b], max(sums[tb], dp[i-1][b-tb]));
                }
            }
        }
        return dp[k][(1<<n)-1];
    }
};
