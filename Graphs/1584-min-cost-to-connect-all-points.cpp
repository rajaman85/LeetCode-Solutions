/*
 * Problem: 1584. Min Cost to Connect All Points
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Prim's MST algorithm using a min-heap over Manhattan distances
 * Time Complexity: O(n^2 log n)
 * Space Complexity: O(n^2)
 * Link: https://leetcode.com/problems/min-cost-to-connect-all-points/
 */

class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();

        vector<int> dist(n, INT_MAX);
        vector<bool> visited(n, false);

        priority_queue<pair<int, int>,
                       vector<pair<int, int>>,
                       greater<pair<int, int>>> pq;

        pq.push({0, 0});
        dist[0] = 0;

        int ans = 0;

        while (!pq.empty()) {
            auto [cost, u] = pq.top();
            pq.pop();

            if (visited[u])
                continue;

            visited[u] = true;
            ans += cost;

            for (int v = 0; v < n; v++) {
                if (!visited[v]) {
                    int d = abs(points[u][0] - points[v][0]) +
                            abs(points[u][1] - points[v][1]);

                    if (d < dist[v]) {
                        dist[v] = d;
                        pq.push({d, v});
                    }
                }
            }
        }

        return ans;
    }
};
