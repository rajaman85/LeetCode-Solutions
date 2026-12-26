/*
 * Problem: 1961. Check If String Is a Prefix of Array
 * Difficulty: Easy
 * Primary Topic: Strings
 * Approach: Concatenate words sequentially checking equality with s
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/
 */

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string temp = "";

        for (string word : words) {
            temp += word;

            if (temp == s) {
                return true;
            }

            if (temp.size() > s.size()) {
                return false;
            }
        }

        return false;
    }
};
