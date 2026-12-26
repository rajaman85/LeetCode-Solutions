/*
 * Problem: 648. Replace Words
 * Difficulty: Medium
 * Primary Topic: Trie
 * Approach: Trie storing dictionary roots to replace sentence words
 * Time Complexity: O(D + S)
 * Space Complexity: O(D + S)
 * Link: https://leetcode.com/problems/replace-words/
 */

class Solution {
public:
    struct Node {
        Node* child[26];
        bool isEnd;

        Node() {
            isEnd = false;
            for (int i = 0; i < 26; i++)
                child[i] = nullptr;
        }
    };

    Node* root = new Node();

    void insert(string word) {
        Node* node = root;

        for (char c : word) {
            int i = c - 'a';

            if (!node->child[i])
                node->child[i] = new Node();

            node = node->child[i];
        }

        node->isEnd = true;
    }

    string replace(string word) {
        Node* node = root;
        string ans;

        for (char c : word) {
            int i = c - 'a';

            if (!node->child[i])
                return word;

            node = node->child[i];
            ans += c;

            if (node->isEnd)
                return ans;
        }

        return word;
    }

    string replaceWords(vector<string>& dictionary, string sentence) {
        for (string word : dictionary)
            insert(word);

        stringstream ss(sentence);
        string word, ans;

        while (ss >> word) {
            if (!ans.empty())
                ans += " ";

            ans += replace(word);
        }

        return ans;
    }
};
