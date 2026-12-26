/*
 * Problem: 99. Recover Binary Search Tree
 * Difficulty: Medium
 * Primary Topic: Trees
 * Approach: Inorder DFS tracking two swapped nodes via prev pointer
 * Time Complexity: O(n)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/recover-binary-search-tree/
 */

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* first=nullptr;
    TreeNode* second=nullptr;
    TreeNode* prev= nullptr;

    void inorder(TreeNode* root){
        if (!root) return;

        inorder(root->left);

        if (prev && prev->val > root->val) {
            if (!first)
                first = prev;
            second = root;
        }
        prev = root;
        inorder(root->right);
    }

    void recoverTree(TreeNode* root) {
        inorder(root);
        swap(first->val, second->val);

    }
};
