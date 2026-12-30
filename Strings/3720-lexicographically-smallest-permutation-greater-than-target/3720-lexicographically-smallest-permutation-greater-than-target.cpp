/*
 * Problem: 3720. Lexicographically Smallest Permutation Greater Than Target
 * Difficulty: Medium
 * Primary Topic: Strings
 * Language: C++
 * Approach: Match longest target prefix using cnt[26], backtrack to first bumpable character, append sorted remainder
 * Time Complexity: O(26 * n)
 * Space Complexity: O(1) extra (O(n) output)
 * Link: https://leetcode.com/problems/lexicographically-smallest-permutation-greater-than-target/
 */

class Solution {
public:
    string lexGreaterPermutation(string s, string target) {
        vector<int> cnt(26, 0);

        for (char c : s)
            cnt[c - 'a']++;

        string quinorath = s;

        int n = s.size();
        int i = 0;

        while (i < n && cnt[target[i] - 'a'] > 0) {
            cnt[target[i] - 'a']--;
            i++;
        }

        for (int j = i; j >= 0; j--) {
            if (j < n) {
                for (int c = target[j] - 'a' + 1; c < 26; c++) {
                    if (cnt[c] > 0) {
                        cnt[c]--;

                        string ans = target.substr(0, j);
                        ans += char('a' + c);

                        for (int k = 0; k < 26; k++) {
                            ans += string(cnt[k], char('a' + k));
                        }

                        return ans;
                    }
                }
            }

            if (j > 0)
                cnt[target[j - 1] - 'a']++;
        }

        return "";
    }
};
