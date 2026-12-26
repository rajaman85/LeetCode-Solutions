/*
 * Problem: 46. Permutations
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: DFS backtracking with a visited array
 * Time Complexity: O(n * n!)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/permutations/
 */

class Solution {
public:
    vector<vector<int>> ans;

    void solve(vector<int>& nums, vector<int>& temp, vector<int>& vis) {
        if (temp.size() == nums.size()) {
            ans.push_back(temp);
            return;
        }

        for (int i = 0; i < nums.size(); i++) {
            if (!vis[i]) {
                vis[i] = 1;
                temp.push_back(nums[i]);

                solve(nums, temp, vis);

                temp.pop_back();
                vis[i] = 0;
            }
        }
    }

    vector<vector<int>> permute(vector<int>& nums) {
        ans.clear();

        vector<int> temp;
        vector<int> vis(nums.size(), 0);

        solve(nums, temp, vis);

        return ans;
    }
};
