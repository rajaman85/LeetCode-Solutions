/*
 * Problem: 315. Count of Smaller Numbers After Self
 * Difficulty: Hard
 * Primary Topic: Arrays
 * Approach: Divide-and-conquer merge sort counting inversions on indices
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/count-of-smaller-numbers-after-self/
 */

class Solution {
public:
    vector<int> countSmaller(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans(n, 0), idx(n);

        for (int i = 0; i < n; i++)
            idx[i] = i;

        function<void(int, int)> solve = [&](int l, int r) {
            if (l >= r) return;

            int mid = l + (r - l) / 2;

            solve(l, mid);
            solve(mid + 1, r);

            vector<int> temp;
            int i = l, j = mid + 1, count = 0;

            while (i <= mid && j <= r) {
                if (nums[idx[j]] < nums[idx[i]]) {
                    temp.push_back(idx[j++]);
                    count++;
                } else {
                    ans[idx[i]] += count;
                    temp.push_back(idx[i++]);
                }
            }

            while (i <= mid) {
                ans[idx[i]] += count;
                temp.push_back(idx[i++]);
            }

            while (j <= r)
                temp.push_back(idx[j++]);

            for (int k = l; k <= r; k++)
                idx[k] = temp[k - l];
        };

        solve(0, n - 1);
        return ans;
    }
};
