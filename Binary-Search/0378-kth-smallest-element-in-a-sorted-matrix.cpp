/*
 * Problem: 378. Kth Smallest Element in a Sorted Matrix
 * Difficulty: Medium
 * Primary Topic: Binary Search
 * Approach: Binary search on value range counting elements <= mid via upper_bound
 * Time Complexity: O(n log n * log(max - min))
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/
 */

class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        int n = matrix.size();
        int low = matrix[0][0];
        int high = matrix[n - 1][n - 1];

        while (low < high) {
            int mid = low + (high - low) / 2;
            int count = 0;

            for (int i = 0; i < n; i++) {
                count += upper_bound(matrix[i].begin(), matrix[i].end(), mid) - matrix[i].begin();
            }

            if (count < k)
                low = mid + 1;
            else
                high = mid;
        }

        return low;
    }
};
