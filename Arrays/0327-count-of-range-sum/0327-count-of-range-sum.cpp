/*
 * Problem: 327. Count of Range Sum
 * Difficulty: Hard
 * Primary Topic: Arrays
 * Approach: Prefix sums with merge sort counting valid range pairs
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/count-of-range-sum/
 */

class Solution {
public:
    int mergeSort(vector<long long>& prefix, int left, int right, int lower, int upper) {
        if (left >= right)
            return 0;

        int mid = left + (right - left) / 2;

        int count = mergeSort(prefix, left, mid, lower, upper) +
                    mergeSort(prefix, mid + 1, right, lower, upper);

        int j = mid + 1, k = mid + 1;

        for (int i = left; i <= mid; i++) {
            while (k <= right && prefix[k] - prefix[i] < lower)
                k++;

            while (j <= right && prefix[j] - prefix[i] <= upper)
                j++;

            count += j - k;
        }

        vector<long long> temp;
        int i = left;
        j = mid + 1;

        while (i <= mid && j <= right) {
            if (prefix[i] <= prefix[j])
                temp.push_back(prefix[i++]);
            else
                temp.push_back(prefix[j++]);
        }

        while (i <= mid)
            temp.push_back(prefix[i++]);

        while (j <= right)
            temp.push_back(prefix[j++]);

        for (int i = left; i <= right; i++)
            prefix[i] = temp[i - left];

        return count;
    }

    int countRangeSum(vector<int>& nums, int lower, int upper) {
        vector<long long> prefix(nums.size() + 1, 0);

        for (int i = 0; i < nums.size(); i++)
            prefix[i + 1] = prefix[i] + nums[i];

        return mergeSort(prefix, 0, prefix.size() - 1, lower, upper);
    }
};
