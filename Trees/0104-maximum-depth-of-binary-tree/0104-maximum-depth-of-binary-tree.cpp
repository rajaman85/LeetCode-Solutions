/*
 * Problem: 104. Maximum Depth of Binary Tree
 * Difficulty: Easy
 * Primary Topic: Trees
 * Approach: Recursive DFS returning 1 + max(left, right)
 * Time Complexity: O(n)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/maximum-depth-of-binary-tree/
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
    int maxDepth(TreeNode* root) {
        int l=0;
        int r=0;

        if(root==nullptr) return 0;

        l=maxDepth(root->left);
        r=maxDepth(root->right);

        return 1+max(l,r);
    }
};
