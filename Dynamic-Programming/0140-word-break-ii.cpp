/*
 * Problem: 140. Word Break II
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Top-down DFS with memoization over starting indices
 * Time Complexity: O(n * 2^n)
 * Space Complexity: O(n * 2^n)
 * Link: https://leetcode.com/problems/word-break-ii/
 */

class Solution {
public:
    unordered_set<string> dict;
    unordered_map<int, vector<string>> dp;

    vector<string> solve(string& s, int start) {
        if (start == s.size())
            return {""};

        if (dp.count(start))
            return dp[start];

        vector<string> ans;
        string word;

        for (int i = start; i < s.size(); i++) {
            word += s[i];

            if (dict.count(word)) {
                vector<string> suffixes = solve(s, i + 1);

                for (string suffix : suffixes) {
                    if (suffix.empty())
                        ans.push_back(word);
                    else
                        ans.push_back(word + " " + suffix);
                }
            }
        }

        return dp[start] = ans;
    }

    vector<string> wordBreak(string s, vector<string>& wordDict) {
        for (string word : wordDict)
            dict.insert(word);

        return solve(s, 0);
    }
};
