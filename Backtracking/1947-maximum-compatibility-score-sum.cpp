/*
 * Problem: 1947. Maximum Compatibility Score Sum
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Precompute pair scores and backtrack with bitmask
 * Time Complexity: O(n^2 * m + n!)
 * Space Complexity: O(n^2)
 * Link: https://leetcode.com/problems/maximum-compatibility-score-sum/
 */

class Solution {
public:
    int ans = 0;

    void solve(int idx, int mask, int score, vector<vector<int>>& points) {
        int n = points.size();

        if (idx == n) {
            ans = max(ans, score);
            return;
        }

        for (int j = 0; j < n; j++) {
            if (!(mask & (1 << j))) {
                solve(idx + 1, mask | (1 << j),
                      score + points[idx][j], points);
            }
        }
    }

    int maxCompatibilitySum(vector<vector<int>>& students,
                            vector<vector<int>>& mentors) {
        int n = students.size();
        int m = students[0].size();

        vector<vector<int>> points(n, vector<int>(n, 0));

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                for (int k = 0; k < m; k++) {
                    if (students[i][k] == mentors[j][k]) {
                        points[i][j]++;
                    }
                }
            }
        }

        ans = 0;
        solve(0, 0, 0, points);

        return ans;
    }
};
