/*
 * Problem: 733. Flood Fill
 * Difficulty: Easy
 * Primary Topic: Graphs
 * Approach: Recursive DFS recoloring connected matching region
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/flood-fill/
 */

class Solution {
public:
    void dfs(vector<vector<int>>& image, int sr, int sc, int color, int oldColor) {
        int m = image.size();
        int n = image[0].size();

        if (sr < 0 || sc < 0 || sr >= m || sc >= n || image[sr][sc] != oldColor)
            return;

        image[sr][sc] = color;

        dfs(image, sr + 1, sc, color, oldColor);
        dfs(image, sr - 1, sc, color, oldColor);
        dfs(image, sr, sc + 1, color, oldColor);
        dfs(image, sr, sc - 1, color, oldColor);
    }

    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        int oldColor = image[sr][sc];

        if (oldColor == color)
            return image;

        dfs(image, sr, sc, color, oldColor);

        return image;
    }
};
