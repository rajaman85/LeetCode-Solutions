/*
 * Problem: 3090. Maximum Length Substring With Two Occurrences
 * Difficulty: Easy
 * Primary Topic: Sliding Window
 * Language: C++
 * Approach: Sliding window with freq[26] shrinking left whenever any character exceeds 2 occurrences
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/maximum-length-substring-with-two-occurrences/
 */

class Solution {
public:
    int maximumLengthSubstring(string s) {
        int freq[26] = {};
        int left = 0, ans = 0;

        for (int right = 0; right < s.size(); right++) {
            freq[s[right] - 'a']++;

            while (freq[s[right] - 'a'] > 2) {
                freq[s[left] - 'a']--;
                left++;
            }

            ans = max(ans, right - left + 1);
        }

        return ans;
    }
};
