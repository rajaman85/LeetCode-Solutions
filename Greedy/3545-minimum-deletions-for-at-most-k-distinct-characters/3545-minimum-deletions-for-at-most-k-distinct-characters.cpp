/*
 * Problem: 3545. Minimum Deletions for At Most K Distinct Characters
 * Difficulty: Easy
 * Primary Topic: Greedy
 * Approach: Count letter frequencies, sort, sum smallest 26 - k counts
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/
 */

class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);

        for (char c : s) {
            freq[c - 'a']++;
        }

        sort(freq.begin(), freq.end());

        int distinct = 0;

        for (int x : freq) {
            if (x > 0) distinct++;
        }

        int ans = 0;

        for (int i = 0; i < 26 - k; i++) {
            ans += freq[i];
        }

        return ans;
    }
};
