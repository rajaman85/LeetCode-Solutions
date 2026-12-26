/*
 * Problem: 473. Matchsticks to Square
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Sort descending and backtrack filling 4 sides with zero-side pruning
 * Time Complexity: O(4^n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/matchsticks-to-square/
 */

class Solution {
public:
    bool dfs(vector<int>& matchsticks, vector<int>& sides, int index, int target) {
        if (index == matchsticks.size()) {
            return true;
        }

        for (int i = 0; i < 4; i++) {
            if (sides[i] + matchsticks[index] <= target) {
                sides[i] += matchsticks[index];

                if (dfs(matchsticks, sides, index + 1, target))
                    return true;

                sides[i] -= matchsticks[index];
            }

            if (sides[i] == 0)
                break;
        }

        return false;
    }

    bool makesquare(vector<int>& matchsticks) {
        int sum = 0;

        for (int x : matchsticks)
            sum += x;

        if (sum % 4 != 0)
            return false;

        int target = sum / 4;

        sort(matchsticks.rbegin(), matchsticks.rend());

        if (matchsticks[0] > target)
            return false;

        vector<int> sides(4, 0);

        return dfs(matchsticks, sides, 0, target);
    }
};
