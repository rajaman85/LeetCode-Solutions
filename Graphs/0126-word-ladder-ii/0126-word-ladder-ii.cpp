/*
 * Problem: 126. Word Ladder II
 * Difficulty: Hard
 * Primary Topic: Graphs
 * Approach: BFS recording shortest-path parents followed by DFS reconstruction
 * Time Complexity: O(N * L * 26 + P)
 * Space Complexity: O(N * L)
 * Link: https://leetcode.com/problems/word-ladder-ii/
 */

class Solution {
public:
    vector<vector<string>> ans;
    unordered_map<string, vector<string>> parent;

    void dfs(string word, string beginWord, vector<string>& path) {
        if (word == beginWord) {
            vector<string> temp = path;
            reverse(temp.begin(), temp.end());
            ans.push_back(temp);
            return;
        }

        for (string p : parent[word]) {
            path.push_back(p);
            dfs(p, beginWord, path);
            path.pop_back();
        }
    }

    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());

        if (!dict.count(endWord)) return {};

        queue<string> q;
        q.push(beginWord);

        unordered_set<string> visited;
        visited.insert(beginWord);

        bool found = false;

        while (!q.empty() && !found) {
            int sz = q.size();
            unordered_set<string> levelVisited;

            while (sz--) {
                string word = q.front();
                q.pop();

                for (int i = 0; i < word.size(); i++) {
                    string next = word;

                    for (char c = 'a'; c <= 'z'; c++) {
                        if (c == word[i]) continue;

                        next[i] = c;

                        if (!dict.count(next)) continue;

                        if (!visited.count(next)) {
                            if (next == endWord) found = true;

                            levelVisited.insert(next);
                            parent[next].push_back(word);
                        }
                    }
                }
            }

            for (string word : levelVisited) {
                visited.insert(word);
                q.push(word);
            }
        }

        if (!found) return {};

        vector<string> path = {endWord};
        dfs(endWord, beginWord, path);

        return ans;
    }
};
