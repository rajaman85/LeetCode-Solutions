/*
 * Problem: 2948. Make Lexicographically Smallest Array by Swapping Elements
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Language: C++
 * Approach: Sort (value, index) pairs, group consecutive elements within limit, sort indices per group
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/make-lexicographically-smallest-array-by-swapping-elements/
 */

class Solution {
public:
    vector<int> lexicographicallySmallestArray(vector<int>& nums, int limit) {
        int n = nums.size();

        vector<pair<int, int>> arr;

        for (int i = 0; i < n; i++)
            arr.push_back({nums[i], i});

        sort(arr.begin(), arr.end());

        vector<int> ans(n);

        int i = 0;

        while (i < n) {
            int j = i + 1;

            while (j < n && arr[j].first - arr[j - 1].first <= limit)
                j++;

            vector<int> values, indices;

            for (int k = i; k < j; k++) {
                values.push_back(arr[k].first);
                indices.push_back(arr[k].second);
            }

            sort(indices.begin(), indices.end());

            for (int k = 0; k < values.size(); k++)
                ans[indices[k]] = values[k];

            i = j;
        }

        return ans;
    }
};
