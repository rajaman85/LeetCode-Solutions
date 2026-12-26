/*
 * Problem: 459. Repeated Substring Pattern
 * Difficulty: Easy
 * Primary Topic: Strings
 * Approach: Check whether s appears inside (s + s) excluding first and last char
 * Time Complexity: O(n) avg, O(n^2) worst
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/repeated-substring-pattern/
 */

class Solution {
public:
    bool repeatedSubstringPattern(string s) {
        string temp = s + s;
        temp = temp.substr(1, temp.size() - 2);

        return temp.find(s) != string::npos;
    }
};
