/*
 * Problem: 3983. Subsequence After One Replacement
 * Difficulty: Medium
 * Primary Topic: Two Pointers
 * Approach: Prefix and suffix greedy subsequence matching across one replacement
 * Time Complexity: O(n + m)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/subsequence-after-one-replacement/
 */

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();

        if (n > m) return false;

        vector<int> left(n + 1, -1);
        vector<int> right(n + 1, -1);

        left[0] = 0;
        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) {
                j++;
            }

            if (j == m) break;

            left[i + 1] = ++j;
        }

        right[n] = m;
        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j < 0) break;

            right[i] = j--;
        }

        for (int i = 0; i < n; i++) {
            if (left[i] != -1 &&
                right[i + 1] != -1 &&
                left[i] < right[i + 1]) {
                return true;
            }
        }

        return false;
    }
};
