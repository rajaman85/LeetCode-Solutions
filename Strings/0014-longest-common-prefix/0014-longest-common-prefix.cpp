/*
 * Problem: 14. Longest Common Prefix
 * Difficulty: Easy
 * Primary Topic: Strings
 * Approach: Horizontal prefix scanning across all strings
 * Time Complexity: O(S)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/longest-common-prefix/
 */

class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        string ans = strs[0];

        for (int i = 1; i < strs.size(); i++) {
            int j = 0;

            while (j < ans.size() && j < strs[i].size() &&
                   ans[j] == strs[i][j]) {
                j++;
            }

            ans = ans.substr(0, j);

            if (ans.empty()) {
                return "";
            }
        }

        return ans;
    }
};
