/*
 * Problem: 1202. Smallest String With Swaps
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Union-Find grouping indices and sorting characters per component
 * Time Complexity: O(n log n + p * alpha(n))
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/smallest-string-with-swaps/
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

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        for (auto &p : pairs)
            unite(p[0], p[1]);

        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++)
            groups[find(i)].push_back(i);

        for (auto &g : groups) {
            vector<int> indices = g.second;
            string chars;

            for (int i : indices)
                chars += s[i];

            sort(indices.begin(), indices.end());
            sort(chars.begin(), chars.end());

            for (int i = 0; i < indices.size(); i++)
                s[indices[i]] = chars[i];
        }

        return s;
    }
};
