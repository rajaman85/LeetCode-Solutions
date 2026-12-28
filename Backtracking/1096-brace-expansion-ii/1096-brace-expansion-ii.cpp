/*
 * Problem: 1096. Brace Expansion II
 * Difficulty: Hard
 * Primary Topic: Backtracking
 * Language: C++
 * Approach: Repeatedly expand the innermost {...} brace group via DFS and deduplicate with std::set
 * Time Complexity: O(S * L log S)
 * Space Complexity: O(S * L)
 * Link: https://leetcode.com/problems/brace-expansion-ii/
 */

class Solution {
public:
    set<string> st;

    void dfs(string s) {
        int j = s.find('}');

        if (j == string::npos) {
            st.insert(s);
            return;
        }

        int i = s.rfind('{', j);

        string prefix = s.substr(0, i);
        string suffix = s.substr(j + 1);
        string inside = s.substr(i + 1, j - i - 1);

        stringstream ss(inside);
        string part;

        while (getline(ss, part, ',')) {
            dfs(prefix + part + suffix);
        }
    }

    vector<string> braceExpansionII(string expression) {
        dfs(expression);
        return vector<string>(st.begin(), st.end());
    }
};
