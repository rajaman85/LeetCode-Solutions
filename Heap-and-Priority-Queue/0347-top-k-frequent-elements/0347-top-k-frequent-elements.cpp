/*
 * Problem: 347. Top K Frequent Elements
 * Difficulty: Medium
 * Primary Topic: Heap and Priority Queue
 * Approach: Frequency map with min-heap capped at size k
 * Time Complexity: O(n log k)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/top-k-frequent-elements/
 */

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;

        for (int x : nums) {
            freq[x]++;
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        for (auto it : freq) {
            pq.push({it.second, it.first});

            if (pq.size() > k) {
                pq.pop();
            }
        }

        vector<int> ans;

        while (!pq.empty()) {
            ans.push_back(pq.top().second);
            pq.pop();
        }

        return ans;
    }
};
