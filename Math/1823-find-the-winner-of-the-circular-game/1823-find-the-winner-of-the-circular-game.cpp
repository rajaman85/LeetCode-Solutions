/*
 * Problem: 1823. Find the Winner of the Circular Game
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Iterative Josephus recurrence formula
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-the-winner-of-the-circular-game/
 */

class Solution {
public:
    int findTheWinner(int n, int k) {
        int w=0;
        for(int i=1;i<=n;i++){
            w=(w+k)%i;
        }
        return w+1;
    }

};
