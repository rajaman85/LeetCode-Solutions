/*
 * Problem: 3561. Resulting String After Adjacent Removals
 * Difficulty: Medium
 * Primary Topic: Stack and Queue
 * Approach: Use string as a stack popping circularly adjacent pairs
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/resulting-string-after-adjacent-removals/
 */

class Solution {
public:
    string resultingString(string s) {
        string ans;

        for (char c : s) {
            if (!ans.empty() &&
                (abs(ans.back() - c) == 1 || abs(ans.back() - c) == 25)) {
                ans.pop_back();
            }
            else {
                ans.push_back(c);
            }
        }

        return ans;
    }
};
