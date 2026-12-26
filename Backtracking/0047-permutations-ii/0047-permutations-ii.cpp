/*
 * Problem: 47. Permutations II
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Sort array and backtrack skipping duplicate branches via used flags
 * Time Complexity: O(n * n!)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/permutations-ii/
 */

class Solution {
public:
    vector<vector<int>> ans;

    void solve(vector<int>& nums, vector<int>& curr, vector<bool>& used) {
        if (curr.size() == nums.size()) {
            ans.push_back(curr);
            return;
        }

        for (int i = 0; i < nums.size(); i++) {
            if (used[i]) continue;

            if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1])
                continue;

            used[i] = true;
            curr.push_back(nums[i]);

            solve(nums, curr, used);

            curr.pop_back();
            used[i] = false;
        }
    }

    vector<vector<int>> permuteUnique(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        vector<int> curr;
        vector<bool> used(nums.size(), false);

        solve(nums, curr, used);

        return ans;
    }
};
