/*
 * Problem: 4153. Maximum Reachable Level
 * Difficulty: Easy
 * Primary Topic: Math
 * Approach: Two-phase greedy level progression across fast (<70) and slow (70..99) rate tiers
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/maximum-reachable-level/
 */

class Solution {
public:
    int maxLevel(int x, int fastRate, int slowRate, int t) {
        if(x<70){
            int levelToSeventy= 70-x;
            int fastLevels= min(levelToSeventy,t/fastRate);
            x+=fastLevels;
            t-=fastLevels*fastRate;
        }
        if(x>=70 && x<100){
            int levelsToMax=100-x;
            int slowLevels = min (levelsToMax, t/slowRate);
            x+=slowLevels;
        }
        return x;
    }
};
