/*
 * Problem: 144. Binary Tree Preorder Traversal
 * Difficulty: Easy
 * Primary Topic: Trees
 * Approach: Recursive DFS preorder traversal (root, left, right)
 * Time Complexity: O(n)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/binary-tree-preorder-traversal/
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
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int>ans;
        function<void (TreeNode*)> df=[&](TreeNode* node){
            if(!node) return;
            ans.push_back(node->val);
            df(node->left);
            df(node->right);
        };
        df(root);
        return ans;
    }
};
