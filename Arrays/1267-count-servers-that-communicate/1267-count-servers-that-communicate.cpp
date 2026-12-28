/*
 * Problem: 1267. Count Servers that Communicate
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Language: C++
 * Approach: Count servers per row and column, then tally cells with row count > 1 or col count > 1
 * Time Complexity: O(m * n)
 * Space Complexity: O(m + n)
 * Link: https://leetcode.com/problems/count-servers-that-communicate/
 */

class Solution {
public:
    int countServers(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<int> rows(m, 0), cols(n, 0);

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    rows[i]++;
                    cols[j]++;
                }
            }
        }

        int ans = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && (rows[i] > 1 || cols[j] > 1)) {
                    ans++;
                }
            }
        }

        return ans;
    }
};
