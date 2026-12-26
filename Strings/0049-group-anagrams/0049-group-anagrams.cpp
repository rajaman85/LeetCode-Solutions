/*
 * Problem: 49. Group Anagrams
 * Difficulty: Medium
 * Primary Topic: Strings
 * Approach: Group strings in unordered_map keyed by sorted characters
 * Time Complexity: O(n * k log k)
 * Space Complexity: O(n * k)
 * Link: https://leetcode.com/problems/group-anagrams/
 */

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> mp;

        for (string s : strs) {
            string temp = s;
            sort(temp.begin(), temp.end());
            mp[temp].push_back(s);
        }

        vector<vector<string>> ans;

        for (auto x : mp)
            ans.push_back(x.second);

        return ans;
    }
};
