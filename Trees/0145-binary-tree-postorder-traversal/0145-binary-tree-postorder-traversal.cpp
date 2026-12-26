/*
 * Problem: 145. Binary Tree Postorder Traversal
 * Difficulty: Easy
 * Primary Topic: Trees
 * Approach: Recursive DFS postorder traversal (left, right, root)
 * Time Complexity: O(n)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/binary-tree-postorder-traversal/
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
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> ans;
        function<void(TreeNode*)> df=[&](TreeNode* node){
            if(!node) return;
            df(node->left);
            df(node->right);
            ans.push_back(node->val);
            };

        df(root);
        return ans;
    }
};
