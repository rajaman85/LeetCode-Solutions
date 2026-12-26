/*
 * Problem: 48. Rotate Image
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Transpose matrix in place and reverse each row
 * Time Complexity: O(n^2)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/rotate-image/
 */

class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = matrix.size();

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                swap(matrix[i][j], matrix[j][i]);
            }
        }

        for (int i = 0; i < n; i++) {
            reverse(matrix[i].begin(), matrix[i].end());
        }
    }
};
