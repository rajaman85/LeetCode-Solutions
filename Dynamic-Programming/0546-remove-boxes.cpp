/*
 * Problem: 546. Remove Boxes
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: 3D interval DP memoizing (l, r, consecutive_count)
 * Time Complexity: O(n^4)
 * Space Complexity: O(n^3)
 * Link: https://leetcode.com/problems/remove-boxes/
 */

class Solution {
public:
    int dp[100][100][101];

    int solve(vector<int>& boxes, int l, int r, int k) {
        if (l > r) return 0;

        if (dp[l][r][k] != -1)
            return dp[l][r][k];

        int ans = solve(boxes, l + 1, r, 0) + (k + 1) * (k + 1);

        for (int i = l + 1; i <= r; i++) {
            if (boxes[i] == boxes[l]) {
                ans = max(ans,
                    solve(boxes, l + 1, i - 1, 0) +
                    solve(boxes, i, r, k + 1));
            }
        }

        return dp[l][r][k] = ans;
    }

    int removeBoxes(vector<int>& boxes) {
        memset(dp, -1, sizeof(dp));
        return solve(boxes, 0, boxes.size() - 1, 0);
    }
};
