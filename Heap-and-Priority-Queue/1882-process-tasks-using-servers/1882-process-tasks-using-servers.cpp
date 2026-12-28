/*
 * Problem: 1882. Process Tasks Using Servers
 * Difficulty: Medium
 * Primary Topic: Heap and Priority Queue
 * Language: C++
 * Approach: Dual min-heaps for available (weight, id) and busy (freeTime, id) servers advancing simulation time
 * Time Complexity: O((n + m) log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/process-tasks-using-servers/
 */

class Solution {
public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> available;

        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> busy;

        int n = servers.size();
        vector<int> ans;

        for (int i = 0; i < n; i++) {
            available.push({servers[i], i});
        }

        long long time = 0;

        for (int i = 0; i < tasks.size(); i++) {
            time = max(time, (long long)i);

            while (!busy.empty() && busy.top().first <= time) {
                int id = busy.top().second;
                busy.pop();
                available.push({servers[id], id});
            }

            if (available.empty()) {
                time = busy.top().first;

                while (!busy.empty() && busy.top().first <= time) {
                    int id = busy.top().second;
                    busy.pop();
                    available.push({servers[id], id});
                }
            }

            auto [weight, id] = available.top();
            available.pop();

            ans.push_back(id);
            busy.push({time + tasks[i], id});
        }

        return ans;
    }
};
