/*
 * Problem: 217. Contains Duplicate
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Approach: Track seen elements using unordered_set
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/contains-duplicate/
 */

class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> s;

        for (int num : nums) {
            if (s.count(num))
                return true;

            s.insert(num);
        }

        return false;
    }
};
