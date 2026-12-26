/*
 * Problem: 503. Next Greater Element II
 * Difficulty: Medium
 * Primary Topic: Stack and Queue
 * Approach: Circular monotonic decreasing stack scanning 2 * n indices
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/next-greater-element-ii/
 */

class Solution {
public:
    vector<int> nextGreaterElements(vector<int>& nums) {
        int n = nums.size();

        vector<int> ans(n, -1);
        stack<int> st;

        for (int i = 0; i < 2 * n; i++) {
            int idx = i % n;

            while (!st.empty() && nums[idx] > nums[st.top()]) {
                ans[st.top()] = nums[idx];
                st.pop();
            }

            if (i < n) {
                st.push(idx);
            }
        }

        return ans;
    }
};
