/*
 * Problem: 2262. Total Appeal of A String
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Incremental contribution DP tracking last index of each letter
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/total-appeal-of-a-string/
 */

class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26, -1);

        long long curr = 0;
        long long ans = 0;

        for (int i = 0; i < s.size(); i++) {
            int c = s[i] - 'a';

            curr += i - last[c];
            ans += curr;

            last[c] = i;
        }

        return ans;
    }
};
