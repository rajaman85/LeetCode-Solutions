/*
 * Problem: 38. Count and Say
 * Difficulty: Medium
 * Primary Topic: Strings
 * Approach: Iterative run-length encoding from 1 to n
 * Time Complexity: O(n * L)
 * Space Complexity: O(L)
 * Link: https://leetcode.com/problems/count-and-say/
 */

class Solution {
public:
    string countAndSay(int n) {
        string s = "1";

        for (int i = 2; i <= n; i++) {
            string temp;
            int j = 0;

            while (j < s.size()) {
                int count = 0;
                char ch = s[j];

                while (j < s.size() && s[j] == ch) {
                    count++;
                    j++;
                }

                temp += to_string(count);
                temp += ch;
            }

            s = temp;
        }

        return s;
    }
};
