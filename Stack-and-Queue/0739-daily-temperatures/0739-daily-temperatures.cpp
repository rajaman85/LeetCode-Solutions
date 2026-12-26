/*
 * Problem: 739. Daily Temperatures
 * Difficulty: Medium
 * Primary Topic: Stack and Queue
 * Approach: Monotonic decreasing stack of day indices
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/daily-temperatures/
 */

class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = temperatures.size();

        vector<int> ans(n, 0);
        stack<int> st;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && temperatures[i] > temperatures[st.top()]) {
                int idx = st.top();
                st.pop();

                ans[idx] = i - idx;
            }

            st.push(i);
        }

        return ans;
    }
};
