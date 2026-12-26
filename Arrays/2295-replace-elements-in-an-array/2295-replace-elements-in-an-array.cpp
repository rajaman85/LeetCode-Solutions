/*
 * Problem: 2295. Replace Elements in an Array
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Maintain value-to-index map while applying operations
 * Time Complexity: O(n + q)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/replace-elements-in-an-array/
 */

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> mp;

        for (int i = 0; i < nums.size(); i++) {
            mp[nums[i]] = i;
        }

        for (auto &op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            int idx = mp[oldVal];

            nums[idx] = newVal;

            mp.erase(oldVal);
            mp[newVal] = idx;
        }

        return nums;
    }
};
