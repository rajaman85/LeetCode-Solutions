/*
 * Problem: 30. Substring with Concatenation of All Words
 * Difficulty: Hard
 * Primary Topic: Sliding Window
 * Approach: Word-length aligned sliding window with frequency hash maps
 * Time Complexity: O(n * w)
 * Space Complexity: O(k * w)
 * Link: https://leetcode.com/problems/substring-with-concatenation-of-all-words/
 */

class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> ans;

        if (words.empty()) return ans;

        unordered_map<string, int> need;
        for (string &word : words)
            need[word]++;

        int n = s.size();
        int wordLen = words[0].size();
        int totalWords = words.size();

        for (int i = 0; i < wordLen; i++) {
            int left = i, count = 0;
            unordered_map<string, int> have;

            for (int right = i; right + wordLen <= n; right += wordLen) {
                string word = s.substr(right, wordLen);

                if (!need.count(word)) {
                    have.clear();
                    count = 0;
                    left = right + wordLen;
                    continue;
                }

                have[word]++;
                count++;

                while (have[word] > need[word]) {
                    string removed = s.substr(left, wordLen);
                    have[removed]--;
                    count--;
                    left += wordLen;
                }

                if (count == totalWords) {
                    ans.push_back(left);

                    string removed = s.substr(left, wordLen);
                    have[removed]--;
                    count--;
                    left += wordLen;
                }
            }
        }

        return ans;
    }
};
