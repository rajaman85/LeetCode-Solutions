/*
 * Problem: 2097. Valid Arrangement of Pairs
 * Difficulty: Hard
 * Primary Topic: Graphs
 * Approach: Hierholzer's DFS algorithm finding Eulerian path
 * Time Complexity: O(E)
 * Space Complexity: O(V + E)
 * Link: https://leetcode.com/problems/valid-arrangement-of-pairs/
 */

class Solution {
public:
    unordered_map<int, vector<int>> adj;
    unordered_map<int, int> in, out;
    vector<int> path;

    void dfs(int node) {
        while (!adj[node].empty()) {
            int next = adj[node].back();
            adj[node].pop_back();
            dfs(next);
        }

        path.push_back(node);
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        for (auto &p : pairs) {
            adj[p[0]].push_back(p[1]);
            out[p[0]]++;
            in[p[1]]++;
        }

        int start = pairs[0][0];

        for (auto &p : pairs) {
            if (out[p[0]] - in[p[0]] == 1) {
                start = p[0];
                break;
            }
        }

        dfs(start);
        reverse(path.begin(), path.end());

        vector<vector<int>> ans;

        for (int i = 1; i < path.size(); i++) {
            ans.push_back({path[i - 1], path[i]});
        }

        return ans;
    }
};
