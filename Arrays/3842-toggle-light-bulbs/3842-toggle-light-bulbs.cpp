/*
 * Problem: 3842. Toggle Light Bulbs
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Approach: Toggle parity bit per bulb index in fixed-size state array
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/toggle-light-bulbs/
 */

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> state(101, 0);
        vector<int> ans;

        for (int x : bulbs) {
            state[x] ^= 1;
        }

        for (int i = 1; i <= 100; i++) {
            if (state[i]) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};
