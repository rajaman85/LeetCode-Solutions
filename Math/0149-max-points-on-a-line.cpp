/*
 * Problem: 149. Max Points on a Line
 * Difficulty: Hard
 * Primary Topic: Math
 * Approach: Anchor each point and count normalized GCD slopes in hash map
 * Time Complexity: O(n^2)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/max-points-on-a-line/
 */

class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        int n = points.size();
        if (n <= 2) return n;

        int ans = 0;

        for (int i = 0; i < n; i++) {
            unordered_map<string, int> mp;
            int duplicate = 0, best = 0;

            for (int j = i + 1; j < n; j++) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];

                if (dx == 0 && dy == 0) {
                    duplicate++;
                    continue;
                }

                int g = gcd(abs(dx), abs(dy));
                dx /= g;
                dy /= g;

                if (dx < 0) {
                    dx = -dx;
                    dy = -dy;
                }

                if (dx == 0) dy = 1;
                if (dy == 0) dx = 1;

                string slope = to_string(dy) + "/" + to_string(dx);

                mp[slope]++;
                best = max(best, mp[slope]);
            }

            ans = max(ans, best + duplicate + 1);
        }

        return ans;
    }
};
