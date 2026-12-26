/*
 * Problem: 684. Redundant Connection
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Disjoint Set Union (Union-Find) finding first cycle edge
 * Time Complexity: O(n * alpha(n))
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/redundant-connection/
 */

class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b)
            return false;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];

        return true;
    }

    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();

        parent.resize(n + 1);
        sz.assign(n + 1, 1);

        for (int i = 0; i <= n; i++)
            parent[i] = i;

        for (auto& e : edges) {
            if (!unite(e[0], e[1]))
                return e;
        }

        return {};
    }
};
