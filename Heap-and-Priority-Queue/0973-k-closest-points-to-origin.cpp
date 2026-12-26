/*
 * Problem: 973. K Closest Points to Origin
 * Difficulty: Medium
 * Primary Topic: Heap and Priority Queue
 * Approach: Max-heap of squared distances capped at size k
 * Time Complexity: O(n log k)
 * Space Complexity: O(k)
 * Link: https://leetcode.com/problems/k-closest-points-to-origin/
 */

class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        priority_queue<pair<int, int>> pq;

        for (int i = 0; i < points.size(); i++) {
            int x = points[i][0];
            int y = points[i][1];
            int dist = x * x + y * y;

            pq.push({dist, i});

            if (pq.size() > k)
                pq.pop();
        }

        vector<vector<int>> ans;

        while (!pq.empty()) {
            ans.push_back(points[pq.top().second]);
            pq.pop();
        }

        return ans;
    }
};
