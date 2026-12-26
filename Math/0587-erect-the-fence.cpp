/*
 * Problem: 587. Erect the Fence
 * Difficulty: Hard
 * Primary Topic: Math
 * Approach: Andrew's monotone chain convex hull including collinear points
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/erect-the-fence/
 */

class Solution {
public:
    long long cross(vector<int>& a, vector<int>& b, vector<int>& c) {
        return 1LL * (b[0] - a[0]) * (c[1] - b[1]) -
               1LL * (b[1] - a[1]) * (c[0] - b[0]);
    }

    vector<vector<int>> outerTrees(vector<vector<int>>& trees) {
        if (trees.size() <= 1) return trees;

        sort(trees.begin(), trees.end());

        vector<vector<int>> hull;

        for (auto& p : trees) {
            while (hull.size() >= 2 &&
                   cross(hull[hull.size() - 2], hull.back(), p) < 0) {
                hull.pop_back();
            }
            hull.push_back(p);
        }

        int lowerSize = hull.size();

        for (int i = trees.size() - 2; i >= 0; i--) {
            while (hull.size() > lowerSize &&
                   cross(hull[hull.size() - 2], hull.back(), trees[i]) < 0) {
                hull.pop_back();
            }
            hull.push_back(trees[i]);
        }

        hull.pop_back();

        sort(hull.begin(), hull.end());
        hull.erase(unique(hull.begin(), hull.end()), hull.end());

        return hull;
    }
};
