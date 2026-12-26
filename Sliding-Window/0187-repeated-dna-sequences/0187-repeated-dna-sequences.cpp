/*
 * Problem: 187. Repeated DNA Sequences
 * Difficulty: Medium
 * Primary Topic: Sliding Window
 * Approach: Fixed-length 10 substring scan with seen/added hash sets
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/repeated-dna-sequences/
 */

class Solution {
public:
    vector<string> findRepeatedDnaSequences(string s) {
        unordered_set<string> seen, added;
        vector<string> ans;

        for (int i = 0; i + 10 <= s.size(); i++) {
            string temp = s.substr(i, 10);

            if (seen.count(temp)) {
                if (!added.count(temp)) {
                    ans.push_back(temp);
                    added.insert(temp);
                }
            } else {
                seen.insert(temp);
            }
        }

        return ans;
    }
};
