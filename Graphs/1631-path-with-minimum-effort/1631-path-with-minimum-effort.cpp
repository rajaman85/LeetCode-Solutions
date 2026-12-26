/*
 * Problem: 1631. Path With Minimum Effort
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Modified Dijkstra minimizing maximum edge height difference
 * Time Complexity: O(m * n * log(m * n))
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/path-with-minimum-effort/
 */

class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int m = heights.size();
        int n = heights[0].size();

        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));

        priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;

        pq.push({0, 0, 0});
        dist[0][0] = 0;

        int dx[] = {0, 0, 1, -1};
        int dy[] = {1, -1, 0, 0};

        while (!pq.empty()) {
            auto curr = pq.top();
            pq.pop();

            int effort = curr[0];
            int x = curr[1];
            int y = curr[2];

            if (x == m - 1 && y == n - 1)
                return effort;

            if (effort > dist[x][y])
                continue;

            for (int k = 0; k < 4; k++) {
                int nx = x + dx[k];
                int ny = y + dy[k];

                if (nx >= 0 && ny >= 0 && nx < m && ny < n) {
                    int newEffort = max(effort, abs(heights[x][y] - heights[nx][ny]));

                    if (newEffort < dist[nx][ny]) {
                        dist[nx][ny] = newEffort;
                        pq.push({newEffort, nx, ny});
                    }
                }
            }
        }

        return 0;
    }
};
