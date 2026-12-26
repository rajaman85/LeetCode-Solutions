/*
 * Problem: 451. Sort Characters By Frequency
 * Difficulty: Medium
 * Primary Topic: Heap and Priority Queue
 * Approach: Character frequency map with max-heap ordering
 * Time Complexity: O(n + k log k)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/sort-characters-by-frequency/
 */

class Solution {
public:
    string frequencySort(string s) {
        unordered_map<char, int> freq;

        for (char c : s) {
            freq[c]++;
        }

        priority_queue<pair<int, char>> pq;

        for (auto it : freq) {
            pq.push({it.second, it.first});
        }

        string ans;

        while (!pq.empty()) {
            auto p = pq.top();
            pq.pop();

            ans += string(p.first, p.second);
        }

        return ans;
    }
};
