/*
 * Problem: 3. Longest Substring Without Repeating Characters
 * Difficulty: Medium
 * Primary Topic: Sliding Window
 * Approach: Variable-size window with unordered_set for unique characters
 * Time Complexity: O(n)
 * Space Complexity: O(min(n, k))
 * Link: https://leetcode.com/problems/longest-substring-without-repeating-characters/
 */

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_set<char> st;
        int left = 0, maxi = 0;

        for (int right = 0; right < s.size(); right++) {
            while (st.count(s[right])) {
                st.erase(s[left]);
                left++;
            }

            st.insert(s[right]);
            maxi = max(maxi, right - left + 1);
        }

        return maxi;
    }
};
