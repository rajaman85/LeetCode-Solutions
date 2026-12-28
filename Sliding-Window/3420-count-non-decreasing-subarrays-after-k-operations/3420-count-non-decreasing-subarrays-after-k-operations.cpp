/*
 * Problem: 3420. Count Non-Decreasing Subarrays After K Operations
 * Difficulty: Hard
 * Primary Topic: Sliding Window
 * Language: C++
 * Approach: Backward two-pointer sliding window with monotonic deque maintaining exact non-decreasing cost
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/count-non-decreasing-subarrays-after-k-operations/
 */

class Solution {
public:
    long long countNonDecreasingSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        deque<int> dq;

        long long ans = 0, cost = 0;
        int r = n - 1;

        for (int l = n - 1; l >= 0; l--) {
            while (!dq.empty() && nums[dq.back()] <= nums[l]) {
                int s = dq.back();
                dq.pop_back();

                int end = dq.empty() ? r + 1 : dq.back();

                cost += 1LL * (end - s) * (nums[l] - nums[s]);
            }

            dq.push_back(l);

            while (cost > k) {
                cost -= nums[dq.front()] - nums[r];

                if (dq.front() == r) {
                    dq.pop_front();
                }

                r--;
            }

            ans += r - l + 1;
        }

        return ans;
    }
};
