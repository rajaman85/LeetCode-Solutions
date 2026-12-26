/*
 * Problem: 211. Design Add and Search Words Data Structure
 * Difficulty: Medium
 * Primary Topic: Trie / Design
 * Approach: Trie with recursive DFS supporting wildcard '.' matching
 * Time Complexity: O(L) insert, O(26^L) worst search
 * Space Complexity: O(T)
 * Link: https://leetcode.com/problems/design-add-and-search-words-data-structure/
 */

class WordDictionary {
public:
    struct TrieNode {
        TrieNode* child[26];
        bool isEnd;

        TrieNode() {
            isEnd = false;
            for (int i = 0; i < 26; i++)
                child[i] = nullptr;
        }
    };

    TrieNode* root;

    WordDictionary() {
        root = new TrieNode();
    }

    void addWord(string word) {
        TrieNode* node = root;

        for (char c : word) {
            int i = c - 'a';

            if (!node->child[i])
                node->child[i] = new TrieNode();

            node = node->child[i];
        }

        node->isEnd = true;
    }

    bool searchHelper(string& word, int index, TrieNode* node) {
        if (index == word.size())
            return node->isEnd;

        char c = word[index];

        if (c == '.') {
            for (int i = 0; i < 26; i++) {
                if (node->child[i] && searchHelper(word, index + 1, node->child[i]))
                    return true;
            }
            return false;
        }

        int i = c - 'a';

        if (!node->child[i])
            return false;

        return searchHelper(word, index + 1, node->child[i]);
    }

    bool search(string word) {
        return searchHelper(word, 0, root);
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */
