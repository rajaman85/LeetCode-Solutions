/*
 * Problem: 1844. Replace All Digits with Characters
 * Difficulty: Easy
 * Primary Topic: Strings
 * Approach: Shift odd-indexed characters in place by previous character
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/replace-all-digits-with-characters/
 */

class Solution {
public:
    string replaceDigits(string s) {
        for (int i = 1; i < s.size(); i += 2) {
            s[i] = s[i - 1] + (s[i] - '0');
        }

        return s;
    }
};
