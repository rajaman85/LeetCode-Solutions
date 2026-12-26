/*
 * Problem: 363. Max Sum of Rectangle No Larger Than K
 * Difficulty: Hard
 * Primary Topic: Binary Search
 * Approach: Row compression with prefix sums and ordered set lower_bound
 * Time Complexity: O(min(m,n)^2 * max(m,n) * log max(m,n))
 * Space Complexity: O(max(m,n))
 * Link: https://leetcode.com/problems/max-sum-of-rectangle-no-larger-than-k/
 */

class Solution {
public:
    int maxSumSubmatrix(vector<vector<int>>& matrix, int k) {
        int m = matrix.size();
        int n = matrix[0].size();

        if (m > n) {
            vector<vector<int>> temp(n, vector<int>(m));

            for (int i = 0; i < m; i++) {
                for (int j = 0; j < n; j++) {
                    temp[j][i] = matrix[i][j];
                }
            }

            matrix = temp;
            swap(m, n);
        }

        int ans = INT_MIN;

        for (int top = 0; top < m; top++) {
            vector<int> sum(n, 0);

            for (int bottom = top; bottom < m; bottom++) {
                for (int j = 0; j < n; j++) {
                    sum[j] += matrix[bottom][j];
                }

                set<int> prefix;
                prefix.insert(0);

                int curr = 0;

                for (int x : sum) {
                    curr += x;

                    auto it = prefix.lower_bound(curr - k);

                    if (it != prefix.end()) {
                        ans = max(ans, curr - *it);
                    }

                    prefix.insert(curr);

                    if (ans == k) return k;
                }
            }
        }

        return ans;
    }
};
