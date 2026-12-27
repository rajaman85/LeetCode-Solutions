/*
 * Problem: 3894. Traffic Signal Color
 * Difficulty: Easy
 * Primary Topic: Math
 * Approach: Direct conditional range mapping for traffic signal timer
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/traffic-signal-color/
 */

class Solution {
public:
    string trafficSignal(int timer) {
        if (timer == 0) return "Green";
        if (timer == 30) return "Orange";
        if (timer > 30 && timer <= 90) return "Red";

        return "Invalid";
    }
};
