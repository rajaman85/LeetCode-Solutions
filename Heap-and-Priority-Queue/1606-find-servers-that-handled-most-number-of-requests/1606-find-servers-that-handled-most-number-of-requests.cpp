/*
 * Problem: 1606. Find Servers That Handled Most Number of Requests
 * Difficulty: Hard
 * Primary Topic: Heap and Priority Queue
 * Language: C++
 * Approach: Ordered set of available servers with lower_bound wrap-around + min-heap of busy finish times
 * Time Complexity: O((n + k) log k)
 * Space Complexity: O(k)
 * Link: https://leetcode.com/problems/find-servers-that-handled-most-number-of-requests/
 */

class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        set<int> available;

        for (int i = 0; i < k; i++) {
            available.insert(i);
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> busy;

        vector<int> count(k, 0);

        for (int i = 0; i < arrival.size(); i++) {
            int time = arrival[i];

            while (!busy.empty() && busy.top().first <= time) {
                available.insert(busy.top().second);
                busy.pop();
            }

            if (available.empty()) continue;

            int start = i % k;

            auto it = available.lower_bound(start);

            if (it == available.end()) {
                it = available.begin();
            }

            int server = *it;

            available.erase(it);
            count[server]++;

            busy.push({time + load[i], server});
        }

        int mx = *max_element(count.begin(), count.end());

        vector<int> ans;

        for (int i = 0; i < k; i++) {
            if (count[i] == mx) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};
