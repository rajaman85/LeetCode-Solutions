/*
 * Problem: 330. Patching Array
 * Difficulty: Hard
 * Primary Topic: Greedy
 * Approach: Maintain smallest unreachable sum and greedily patch by doubling
 * Time Complexity: O(m + log n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/patching-array/
 */

class Solution {
public:
    int minPatches(vector<int>& nums, int n) {
        long long miss = 1;
        int i = 0, patches = 0;

        while (miss <= n) {
            if (i < nums.size() && nums[i] <= miss) {
                miss += nums[i];
                i++;
            } else {
                miss *= 2;
                patches++;
            }
        }

        return patches;
    }
};
