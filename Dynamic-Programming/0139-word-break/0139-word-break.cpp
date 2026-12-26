/*
 * Problem: 139. Word Break
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: 1D bottom-up DP checking dictionary substrings via unordered_set
 * Time Complexity: O(n^2 * L)
 * Space Complexity: O(n + D)
 * Link: https://leetcode.com/problems/word-break/
 */

class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> st(wordDict.begin(), wordDict.end());

        int n = s.size();
        vector<bool> dp(n + 1, false);
        dp[0] = true;

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {
                if (dp[j] && st.count(s.substr(j, i - j))) {
                    dp[i] = true;
                    break;
                }
            }
        }

        return dp[n];
    }
};
