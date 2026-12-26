/*
 * Problem: 1203. Sort Items by Groups Respecting Dependencies
 * Difficulty: Hard
 * Primary Topic: Graphs
 * Approach: Two-level Kahn's topological sort for groups and items
 * Time Complexity: O(V + E)
 * Space Complexity: O(V + E)
 * Link: https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/
 */

class Solution {
public:
    vector<int> topoSort(vector<unordered_set<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        vector<int> ans;

        for (int i = 0; i < adj.size(); i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            ans.push_back(u);

            for (int v : adj[u]) {
                indegree[v]--;

                if (indegree[v] == 0)
                    q.push(v);
            }
        }

        if (ans.size() != adj.size())
            return {};

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<unordered_set<int>> itemAdj(n), groupAdj(m);
        vector<int> itemIn(n, 0), groupIn(m, 0);

        for (int i = 0; i < n; i++) {
            for (int j : beforeItems[i]) {
                if (group[i] == group[j]) {
                    if (itemAdj[j].insert(i).second)
                        itemIn[i]++;
                }
                else {
                    if (groupAdj[group[j]].insert(group[i]).second)
                        groupIn[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topoSort(itemAdj, itemIn);
        vector<int> groupOrder = topoSort(groupAdj, groupIn);

        if (itemOrder.empty() || groupOrder.empty())
            return {};

        vector<vector<int>> items(m);

        for (int i : itemOrder)
            items[group[i]].push_back(i);

        vector<int> ans;

        for (int g : groupOrder) {
            for (int i : items[g])
                ans.push_back(i);
        }

        return ans;
    }
};
