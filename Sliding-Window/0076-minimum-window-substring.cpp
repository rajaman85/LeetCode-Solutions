/*
 * Problem: 76. Minimum Window Substring
 * Difficulty: Hard
 * Primary Topic: Sliding Window
 * Approach: Expand right pointer and shrink left using character frequency map
 * Time Complexity: O(n + m)
 * Space Complexity: O(k)
 * Link: https://leetcode.com/problems/minimum-window-substring/
 */

class Solution {
public:
    string minWindow(string s, string t) {
        unordered_map<char, int> mp;

        for (char c : t)
            mp[c]++;

        int left = 0, count = t.size();
        int start = 0, minLen = INT_MAX;

        for (int right = 0; right < s.size(); right++) {
            if (mp[s[right]] > 0)
                count--;

            mp[s[right]]--;

            while (count == 0) {
                if (right - left + 1 < minLen) {
                    minLen = right - left + 1;
                    start = left;
                }

                mp[s[left]]++;

                if (mp[s[left]] > 0)
                    count++;

                left++;
            }
        }

        return minLen == INT_MAX ? "" : s.substr(start, minLen);
    }
};
