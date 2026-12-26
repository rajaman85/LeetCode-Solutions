/*
 * Problem: 438. Find All Anagrams in a String
 * Difficulty: Medium
 * Primary Topic: Sliding Window
 * Approach: Fixed-size sliding window maintaining 26-letter frequency difference
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-all-anagrams-in-a-string/
 */

class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> ans;
        vector<int> freq(26, 0);

        for (char c : p)
            freq[c - 'a']++;

        int left = 0;

        for (int right = 0; right < s.size(); right++) {
            freq[s[right] - 'a']--;

            if (right - left + 1 > p.size()) {
                freq[s[left] - 'a']++;
                left++;
            }

            if (right - left + 1 == p.size()) {
                bool valid = true;

                for (int i = 0; i < 26; i++) {
                    if (freq[i] != 0) {
                        valid = false;
                        break;
                    }
                }

                if (valid)
                    ans.push_back(left);
            }
        }

        return ans;
    }
};
