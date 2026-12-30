/*
 * Problem: 3876. Construct Uniform Parity Array II
 * Difficulty: Medium
 * Primary Topic: Math
 * Language: C++
 * Approach: Check whether all elements are even (!hasOdd) or the smallest element is odd (mn % 2 == 1)
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/construct-uniform-parity-array-ii/
 */

class Solution {
public:
    bool uniformArray(vector<int>& nums1) {
        int mn = INT_MAX;
        bool hasOdd = false;

        for (int x : nums1) {
            mn = min(mn, x);
            if (x % 2)
                hasOdd = true;
        }

        return mn % 2 == 1 || !hasOdd;
    }
};
