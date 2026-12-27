/*
 * Problem: 2076. Process Restricted Friend Requests
 * Difficulty: Hard
 * Primary Topic: Graphs
 * Approach: Union-Find (DSU) checking every restriction pair before uniting
 * Time Complexity: O(q * (r * alpha(n)))
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/process-restricted-friend-requests/
 */

class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                               vector<vector<int>>& requests) {
        parent.resize(n);
        sz.assign(n, 1);

        iota(parent.begin(), parent.end(), 0);

        vector<bool> ans;

        for (auto& req : requests) {
            int u = find(req[0]);
            int v = find(req[1]);

            bool valid = true;

            for (auto& r : restrictions) {
                int a = find(r[0]);
                int b = find(r[1]);

                if ((a == u && b == v) || (a == v && b == u)) {
                    valid = false;
                    break;
                }
            }

            ans.push_back(valid);

            if (valid)
                unite(u, v);
        }

        return ans;
    }
};
