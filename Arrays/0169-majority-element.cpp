/*
 * Problem: 169. Majority Element
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Approach: Boyer-Moore majority voting algorithm
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/majority-element/
 */

class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int candidate = 0, count = 0;

        for (int x : nums) {
            if (count == 0)
                candidate = x;

            if (x == candidate)
                count++;
            else
                count--;
        }

        return candidate;
    }
};
