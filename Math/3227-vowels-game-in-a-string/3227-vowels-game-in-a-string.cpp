/*
 * Problem: 3227. Vowels Game in a String
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Game theory check: Alice wins iff s contains at least one vowel
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/vowels-game-in-a-string/
 */

class Solution {
public:
    bool doesAliceWin(string s) {
        for(char c :s){
            if(c=='a'||c=='e'||c=='i'||c=='o'||c=='u') return true;
        }
        return false;
    }
};
