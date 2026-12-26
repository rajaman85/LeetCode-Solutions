/*
 * Problem: 2301. Match Substring After Replacement
 * Difficulty: Hard
 * Primary Topic: Strings
 * Approach: 128x128 replacement lookup table with substring matching
 * Time Complexity: O(n * m)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/match-substring-after-replacement/
 */

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool can[128][128] = {};

        for (int i = 0; i < 128; i++)
            can[i][i] = true;

        for (auto &p : mappings)
            can[(unsigned char)p[0]][(unsigned char)p[1]] = true;

        int n = s.size(), m = sub.size();

        if (m > n) return false;

        for (int i = 0; i <= n - m; i++) {
            bool match = true;

            for (int j = 0; j < m; j++) {
                unsigned char a = sub[j];
                unsigned char b = s[i + j];

                if (!can[a][b]) {
                    match = false;
                    break;
                }
            }

            if (match) return true;
        }

        return false;
    }
};
