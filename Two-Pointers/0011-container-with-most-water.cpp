/*
 * Problem: 11. Container With Most Water
 * Difficulty: Medium
 * Primary Topic: Two Pointers
 * Approach: Greedy inward two-pointer sweep from both ends
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/container-with-most-water/
 */

class Solution {
public:
    int maxArea(vector<int>& height) {
        int left = 0;
        int right = height.size() - 1;
        int ans = 0;

        while (left < right) {
            int h = min(height[left], height[right]);
            int width = right - left;

            ans = max(ans, h * width);

            if (height[left] < height[right]) {
                left++;
            }
            else {
                right--;
            }
        }

        return ans;
    }
};
