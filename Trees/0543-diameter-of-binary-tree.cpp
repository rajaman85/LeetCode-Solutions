/*
 * Problem: 543. Diameter of Binary Tree
 * Difficulty: Easy
 * Primary Topic: Trees
 * Approach: Post-order DFS tracking maximum left + right depth sum
 * Time Complexity: O(n)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/diameter-of-binary-tree/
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
    int d=0;
    int dpt(TreeNode* node){
        if (!node) return 0;

        int l=dpt(node->left);
        int r=dpt(node->right);

        d=max(d,l+r);
        return 1+max(l,r);
    }
    int diameterOfBinaryTree(TreeNode* root) {
        dpt(root);
        return d;
    }
};
