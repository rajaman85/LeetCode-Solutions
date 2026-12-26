/*
 * Problem: 39. Combination Sum
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Sort candidates and backtrack allowing element reuse with pruning
 * Time Complexity: O(2^(t/m))
 * Space Complexity: O(t/m)
 * Link: https://leetcode.com/problems/combination-sum/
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
            if (candidates[i] > target) break;

            curr.push_back(candidates[i]);

            solve(candidates, target - candidates[i], i, curr);

            curr.pop_back();
        }
    }

    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());

        vector<int> curr;
        solve(candidates, target, 0, curr);

        return ans;
    }
};
