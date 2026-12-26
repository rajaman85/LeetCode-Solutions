/*
 * Problem: 292. Nim Game
 * Difficulty: Easy
 * Primary Topic: Math
 * Approach: Game theory winning condition n % 4 != 0
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/nim-game/
 */

class Solution {
public:
    bool canWinNim(int n) {
        if(n%4==0){
            return false;
        }
        else{
            return true;
        }
    }
};
