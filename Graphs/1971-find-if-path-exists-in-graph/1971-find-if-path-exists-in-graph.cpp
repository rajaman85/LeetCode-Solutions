/*
 * Problem: 1971. Find if Path Exists in Graph
 * Difficulty: Easy
 * Primary Topic: Graphs
 * Approach: Adjacency list with recursive DFS reachability check
 * Time Complexity: O(V + E)
 * Space Complexity: O(V + E)
 * Link: https://leetcode.com/problems/find-if-path-exists-in-graph/
 */

class Solution {
public:
    bool validPath(int n, vector<vector<int>>& edges, int source, int destination) {
        vector<vector<int>> adj(n);

        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<bool> visited(n, false);

        return dfs(source, destination, adj, visited);
    }

    bool dfs(int node, int destination, vector<vector<int>>& adj, vector<bool>& visited) {
        if (node == destination)
            return true;

        visited[node] = true;

        for (int next : adj[node]) {
            if (!visited[next] && dfs(next, destination, adj, visited))
                return true;
        }

        return false;
    }
};
