/*
 * Problem: 2029. Stone Game IX
 * Difficulty: Medium
 * Primary Topic: Math
 * Language: C++
 * Approach: Modulo-3 remainder counting with game-theory parity winning condition
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/stone-game-ix/
 */

class Solution {
public:
    bool stoneGameIX(vector<int>& stones) {
        int cnt[3] = {};

        for (int x : stones)
            cnt[x % 3]++;

        if (cnt[0] % 2 == 0)
            return cnt[1] > 0 && cnt[2] > 0;

        return abs(cnt[1] - cnt[2]) > 2;
    }
};
