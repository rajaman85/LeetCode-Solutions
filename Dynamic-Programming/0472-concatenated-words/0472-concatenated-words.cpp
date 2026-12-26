/*
 * Problem: 472. Concatenated Words
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Sort words by length and run 1D Word Break DP against shorter words
 * Time Complexity: O(N * L^3)
 * Space Complexity: O(N * L)
 * Link: https://leetcode.com/problems/concatenated-words/
 */

class Solution {
public:
    vector<string> findAllConcatenatedWordsInADict(vector<string>& words) {
        unordered_set<string> dict;
        vector<string> ans;

        sort(words.begin(), words.end(), [](string& a, string& b) {
            return a.size() < b.size();
        });

        for (string word : words) {
            if (word.empty()) continue;

            int n = word.size();
            vector<bool> dp(n + 1, false);
            dp[0] = true;

            for (int i = 1; i <= n; i++) {
                for (int j = 0; j < i; j++) {
                    if (dp[j] && dict.count(word.substr(j, i - j))) {
                        dp[i] = true;
                        break;
                    }
                }
            }

            if (dp[n]) {
                ans.push_back(word);
            }

            dict.insert(word);
        }

        return ans;
    }
};
