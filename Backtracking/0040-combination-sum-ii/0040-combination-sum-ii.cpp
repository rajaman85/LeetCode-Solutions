/*
 * Problem: 40. Combination Sum II
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Sort candidates and backtrack skipping same-level duplicates
 * Time Complexity: O(2^n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/combination-sum-ii/
 */

class Solution {
public:
    vector<vector<int>> ans;

    void solve(vector<int>& candidates, int target, int index, vector<int>& curr) {
        if (target == 0) {
            ans.push_back(curr);
            return;
        }

        for (int i = index; i < candidates.size(); i++) {
            if (i > index && candidates[i] == candidates[i - 1])
                continue;

            if (candidates[i] > target)
                break;

            curr.push_back(candidates[i]);

            solve(candidates, target - candidates[i], i + 1, curr);

            curr.pop_back();
        }
    }

    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());

        vector<int> curr;
        solve(candidates, target, 0, curr);

        return ans;
    }
};
