/*
 * Problem: 3432. Count Partitions with Even Sum Difference
 * Difficulty: Easy
 * Primary Topic: Math
 * Approach: Parity observation: even total sum gives n - 1 valid partitions
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/count-partitions-with-even-sum-difference/
 */

class Solution {
public:
    int countPartitions(vector<int>& nums) {
        int sum = 0;

        for (int x : nums)
            sum += x;

        if (sum % 2 == 0)
            return nums.size() - 1;

        return 0;
    }
};
