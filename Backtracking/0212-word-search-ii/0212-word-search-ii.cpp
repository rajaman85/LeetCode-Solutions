/*
 * Problem: 212. Word Search II
 * Difficulty: Hard
 * Primary Topic: Backtracking
 * Approach: Build Trie of words and backtrack across the board pruning matches
 * Time Complexity: O(m * n * 4 * 3^(L-1))
 * Space Complexity: O(T)
 * Link: https://leetcode.com/problems/word-search-ii/
 */

class Solution {
public:
    struct TrieNode {
        TrieNode* child[26] = {};
        string word = "";
    };

    TrieNode* root = new TrieNode();

    void insert(string word) {
        TrieNode* node = root;

        for (char c : word) {
            int i = c - 'a';

            if (!node->child[i])
                node->child[i] = new TrieNode();

            node = node->child[i];
        }

        node->word = word;
    }

    void dfs(vector<vector<char>>& board, int r, int c, TrieNode* node, vector<string>& ans) {
        char ch = board[r][c];

        if (ch == '#' || !node->child[ch - 'a'])
            return;

        node = node->child[ch - 'a'];

        if (node->word != "") {
            ans.push_back(node->word);
            node->word = "";
        }

        board[r][c] = '#';

        int m = board.size();
        int n = board[0].size();

        if (r > 0) dfs(board, r - 1, c, node, ans);
        if (r < m - 1) dfs(board, r + 1, c, node, ans);
        if (c > 0) dfs(board, r, c - 1, node, ans);
        if (c < n - 1) dfs(board, r, c + 1, node, ans);

        board[r][c] = ch;
    }

    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        for (string word : words)
            insert(word);

        vector<string> ans;

        int m = board.size();
        int n = board[0].size();

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                dfs(board, i, j, root, ans);
            }
        }

        return ans;
    }
};
