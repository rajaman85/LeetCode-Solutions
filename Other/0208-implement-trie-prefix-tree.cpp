/*
 * Problem: 208. Implement Trie (Prefix Tree)
 * Difficulty: Medium
 * Primary Topic: Trie / Design
 * Approach: Prefix tree with 26-pointer child arrays per node
 * Time Complexity: O(L) per op
 * Space Complexity: O(T)
 * Link: https://leetcode.com/problems/implement-trie-prefix-tree/
 */

class Trie {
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

    Node* root;

    Trie() {
        root = new Node();
    }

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

    bool search(string word) {
        Node* node = root;

        for (char c : word) {
            int i = c - 'a';

            if (!node->child[i])
                return false;

            node = node->child[i];
        }

        return node->isEnd;
    }

    bool startsWith(string prefix) {
        Node* node = root;

        for (char c : prefix) {
            int i = c - 'a';

            if (!node->child[i])
                return false;

            node = node->child[i];
        }

        return true;
    }
};
