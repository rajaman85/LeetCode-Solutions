/*
 * Problem: 496. Next Greater Element I
 * Difficulty: Easy
 * Primary Topic: Stack and Queue
 * Approach: Monotonic decreasing stack populating next-greater hash map
 * Time Complexity: O(n + m)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/next-greater-element-i/
 */

class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> mp;
        stack<int> st;

        for (int x : nums2) {
            while (!st.empty() && st.top() < x) {
                mp[st.top()] = x;
                st.pop();
            }

            st.push(x);
        }

        vector<int> ans;

        for (int x : nums1) {
            if (mp.find(x) != mp.end())
                ans.push_back(mp[x]);
            else
                ans.push_back(-1);
        }

        return ans;
    }
};
