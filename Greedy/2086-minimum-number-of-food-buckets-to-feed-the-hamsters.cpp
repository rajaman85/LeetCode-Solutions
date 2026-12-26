/*
 * Problem: 2086. Minimum Number of Food Buckets to Feed the Hamsters
 * Difficulty: Medium
 * Primary Topic: Greedy
 * Approach: Place bucket on right of hamster when available, else left
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/
 */

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int ans = 0;

        for (int i = 0; i < n; i++) {
            if (hamsters[i] != 'H') continue;

            if (i > 0 && hamsters[i - 1] == 'B')
                continue;

            if (i + 1 < n && hamsters[i + 1] == '.') {
                hamsters[i + 1] = 'B';
                ans++;
            }
            else if (i > 0 && hamsters[i - 1] == '.') {
                hamsters[i - 1] = 'B';
                ans++;
            }
            else {
                return -1;
            }
        }

        return ans;
    }
};
