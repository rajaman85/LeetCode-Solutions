/*
 * Problem: 5. Longest Palindromic Substring
 * Difficulty: Medium
 * Primary Topic: Strings
 * Approach: Expand around every odd and even palindrome center
 * Time Complexity: O(n^2)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/longest-palindromic-substring/
 */

class Solution {
public:
    string longestPalindrome(string s) {
        int n = s.size();
        int start = 0, maxLen = 1;

        for (int i = 0; i < n; i++) {
            int l = i, r = i;

            while (l >= 0 && r < n && s[l] == s[r]) {
                if (r - l + 1 > maxLen) {
                    start = l;
                    maxLen = r - l + 1;
                }
                l--;
                r++;
            }

            l = i;
            r = i + 1;

            while (l >= 0 && r < n && s[l] == s[r]) {
                if (r - l + 1 > maxLen) {
                    start = l;
                    maxLen = r - l + 1;
                }
                l--;
                r++;
            }
        }

        return s.substr(start, maxLen);
    }
};
