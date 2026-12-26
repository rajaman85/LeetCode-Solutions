/*
 * Problem: 164. Maximum Gap
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Bucket sort using pigeonhole principle to compute max gap
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/maximum-gap/
 */

class Solution {
public:
    int maximumGap(vector<int>& nums) {
        int n = nums.size();

        if (n < 2) return 0;

        int mn = *min_element(nums.begin(), nums.end());
        int mx = *max_element(nums.begin(), nums.end());

        if (mn == mx) return 0;

        int size = max(1, (mx - mn) / (n - 1));
        int count = (mx - mn) / size + 1;

        vector<int> bucketMin(count, INT_MAX);
        vector<int> bucketMax(count, INT_MIN);

        for (int x : nums) {
            int idx = (x - mn) / size;
            bucketMin[idx] = min(bucketMin[idx], x);
            bucketMax[idx] = max(bucketMax[idx], x);
        }

        int ans = 0;
        int prev = mn;

        for (int i = 0; i < count; i++) {
            if (bucketMin[i] == INT_MAX) continue;

            ans = max(ans, bucketMin[i] - prev);
            prev = bucketMax[i];
        }

        return ans;
    }
};
