/*
 * Problem: 2904. Shortest and Lexicographically Smallest Beautiful String
 * Difficulty: Medium
 * Primary Topic: Sliding Window
 * Language: C++
 * Approach: Variable sliding window tracking k ones, trimming leading zeros, and comparing lexicographically
 * Time Complexity: O(n^2) worst / O(n) typical
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/shortest-and-lexicographically-smallest-beautiful-string/
 */

class Solution {
public:
    string shortestBeautifulSubstring(string s, int k) {
        int n = s.size(), left = 0, ones = 0;
        int bestLen = n + 1, bestStart = -1;

        for (int right = 0; right < n; right++) {
            ones += s[right] == '1';

            while (ones > k) {
                ones -= s[left++] == '1';
            }

            while (ones == k && s[left] == '0') {
                left++;
            }

            if (ones == k) {
                int len = right - left + 1;

                if (len < bestLen ||
                    (len == bestLen && s.compare(left, len, s, bestStart, bestLen) < 0)) {
                    bestLen = len;
                    bestStart = left;
                }
            }
        }

        return bestStart == -1 ? "" : s.substr(bestStart, bestLen);
    }
};
