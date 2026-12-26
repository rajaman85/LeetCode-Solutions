/*
 * Problem: 239. Sliding Window Maximum
 * Difficulty: Hard
 * Primary Topic: Sliding Window
 * Approach: Monotonic decreasing deque of indices
 * Time Complexity: O(n)
 * Space Complexity: O(k)
 * Link: https://leetcode.com/problems/sliding-window-maximum/
 */

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        deque<int> dq;
        vector<int> ans;

        for (int i = 0; i < nums.size(); i++) {
            while (!dq.empty() && dq.front() <= i - k) {
                dq.pop_front();
            }

            while (!dq.empty() && nums[dq.back()] <= nums[i]) {
                dq.pop_back();
            }

            dq.push_back(i);

            if (i >= k - 1) {
                ans.push_back(nums[dq.front()]);
            }
        }

        return ans;
    }
};
