/*
 * Problem: 686. Repeated String Match
 * Difficulty: Medium
 * Primary Topic: Strings
 * Approach: Repeat string until length >= b and check find() up to +1 repeat
 * Time Complexity: O(n * m)
 * Space Complexity: O(n + m)
 * Link: https://leetcode.com/problems/repeated-string-match/
 */

class Solution {
public:
    int repeatedStringMatch(string a, string b) {
        string temp = a;
        int count = 1;

        while (temp.size() < b.size()) {
            temp += a;
            count++;
        }

        if (temp.find(b) != string::npos)
            return count;

        temp += a;
        count++;

        if (temp.find(b) != string::npos)
            return count;

        return -1;
    }
};
