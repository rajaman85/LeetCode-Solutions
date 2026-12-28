/*
 * Problem: 3964. Minimum Lights to Illuminate a Road
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Language: C++
 * Approach: Difference array marking initial bulbs plus greedy left-to-right sweep adding bulbs at i+1
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/minimum-lights-to-illuminate-a-road/
 */

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> ravelunico = lights;
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (ravelunico[i] > 0) {
                int l = max(0, i - ravelunico[i]);
                int r = min(n - 1, i + ravelunico[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        int ans = 0, coverage = 0;

        for (int i = 0; i < n; i++) {
            coverage += diff[i];

            if (coverage == 0) {
                ans++;

                coverage++;
                diff[min(n, i + 3)]--;
            }
        }

        return ans;
    }
};
