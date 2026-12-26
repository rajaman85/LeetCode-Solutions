/*
 * Problem: 78. Subsets
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Include/exclude recursive DFS generating all subsets
 * Time Complexity: O(n * 2^n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/subsets/
 */

class Solution {
public:
    vector<vector<int>> ans;

    void solve(int idx, vector<int>& nums, vector<int>& temp) {
        if (idx == nums.size()) {
            ans.push_back(temp);
            return;
        }

        temp.push_back(nums[idx]);
        solve(idx + 1, nums, temp);

        temp.pop_back();
        solve(idx + 1, nums, temp);
    }

    vector<vector<int>> subsets(vector<int>& nums) {
        ans.clear();
        vector<int> temp;

        solve(0, nums, temp);

        return ans;
    }
};
