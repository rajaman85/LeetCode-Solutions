# 94. Binary Tree Inorder Traversal

## A. Problem Overview

- **Problem #:** 94
- **Title:** Binary Tree Inorder Traversal
- **Difficulty:** Easy
- **Topics & Patterns:** Stack, Tree, Depth-First Search, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/binary-tree-inorder-traversal/](https://leetcode.com/problems/binary-tree-inorder-traversal/)
- **C++ Solution:** [0094-binary-tree-inorder-traversal.cpp](./0094-binary-tree-inorder-traversal.cpp)

## B. Understand the Problem

- **What is given?** The `root` pointer of a binary tree (may be `nullptr`).
- **What to find?** The values of all nodes listed in **inorder** sequence.
- **Conditions:** Inorder traversal visits every node in the exact order:
  1. Entire **Left** subtree
  2. Current **Node** (root)
  3. Entire **Right** subtree
- **Expected output?** A `vector<int>` containing the visited values (empty vector if `root == nullptr`).

## C. Examples

### Example 1

```text
Input: root = [1,null,2,3]
Output: [1,3,2]
```

Tree is `1` with right child `2`, and `2` has left child `3`. Visiting Left -> Root -> Right gives `1`, then `2`'s left (`3`), then `2`.

### Example 2

```text
Input: root = [1,2,3,4,5,null,8,null,null,6,7,9]
Output: [4,2,6,5,7,1,3,9,8]
```

Left subtree of `1` yields `[4, 2, 6, 5, 7]`, then root `1`, then right subtree yields `[3, 9, 8]`.

### Example 3

```text
Input: root = []
Output: []
```

Empty tree returns an empty list.

### Example 4

```text
Input: root = [1]
Output: [1]
```

Single node returns `[1]`.

### Constraints

- The number of nodes in the tree is in the range `[0, 100]`.
- `-100 <= Node.val <= 100`

### Follow up

Recursive solution is trivial, could you do it iteratively?

## D. Brute Force Approach

Inorder traversal is already a fundamental `O(n)` visit-each-node-once operation — there is no slower brute-force baseline worth comparing against. Every node must be read at least once to output its value.

## E. Optimized Approach

The submitted solution uses **Recursive Depth-First Search (DFS)**:

- **Main observation:** A binary tree is defined recursively — its left and right children are themselves smaller binary trees. Therefore, `inorder(node)` simply calls `inorder(node->left)`, records `node->val`, and calls `inorder(node->right)`.
- **Data structures:**
  - `vector<int> ans` to store the output sequence.
  - Implicit program call stack (one stack frame per ancestor along the current root-to-node path).
  - A recursive lambda wrapped in `std::function<void(TreeNode*)>` inside `inorderTraversal`.
- **Follow-up / alternative approaches:**
  - **Iterative with explicit `stack<TreeNode*>`:** Push all left children down to `nullptr`, pop, record `val`, move to `right`. Same `O(n)` time and `O(h)` space, avoids call-stack overflow on very deep trees.
  - **Morris Traversal (threaded binary tree):** Temporarily links each node's inorder predecessor's `right` pointer back to the node, achieving `O(n)` time and **`O(1)`** extra space (while restoring the tree structure).
- **Beginner intuition:** Imagine standing at every node and making three rules: "Always finish everything to my left first, then write down my own number, then finish everything to my right."

## F. Step-by-Step Dry Run

Trace with **Example 1:** `root = [1, null, 2, 3]` (`1 -> right: 2 -> left: 3`).

| Step | Call Stack (Top = Active) | Action | `ans` |
| --- | --- | --- | --- |
| 1 | `df(1)` | calls `df(1->left)` = `df(null)` | `[]` |
| 2 | `df(1), df(null)` | `!node` -> returns | `[]` |
| 3 | `df(1)` | `ans.push_back(1)` | `[1]` |
| 4 | `df(1)` | calls `df(1->right)` = `df(2)` | `[1]` |
| 5 | `df(1), df(2)` | calls `df(2->left)` = `df(3)` | `[1]` |
| 6 | `df(1), df(2), df(3)` | calls `df(3->left)` = `df(null)` -> returns | `[1]` |
| 7 | `df(1), df(2), df(3)` | `ans.push_back(3)` | `[1, 3]` |
| 8 | `df(1), df(2), df(3)` | calls `df(3->right)` = `df(null)` -> returns, pops `df(3)` | `[1, 3]` |
| 9 | `df(1), df(2)` | `ans.push_back(2)` | `[1, 3, 2]` |
| 10 | `df(1), df(2)` | calls `df(2->right)` = `df(null)` -> returns, pops `df(2)` | `[1, 3, 2]` |
| 11 | `df(1)` | returns | **`[1, 3, 2]`** |

## G. Visual Explanation

```mermaid
flowchart TD
    N1["Node 1 (visit #1)"] --> L1["null"]
    N1 --> N2["Node 2 (visit #3)"]
    N2 --> N3["Node 3 (visit #2)"]
    N2 --> R2["null"]
```

The labels show the exact inorder recording order: `1` (its left is `null`), then `3` (left child of `2`), then `2` itself -> `[1, 3, 2]`.

## H. C++ Solution

```cpp
/*
 * Problem: 94. Binary Tree Inorder Traversal
 * Difficulty: Easy
 * Primary Topic: Trees
 * Approach: Recursive DFS inorder traversal (left, root, right)
 * Time Complexity: O(n)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/binary-tree-inorder-traversal/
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
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int>ans;
        function <void(TreeNode*)> df=[&](TreeNode* node){
            if(!node) return ;
            df(node->left);
            ans.push_back(node->val);
            df(node->right);

        };
        df(root);
        return ans;
    }
};
```

- `vector<int> ans;` — collects node values in traversal order.
- `function<void(TreeNode*)> df = [&](TreeNode* node) { ... };` — defines a recursive helper lambda capturing `ans` by reference. (Note: a plain member helper method avoids the tiny type-erasure overhead of `std::function`, though it makes no practical difference here.)
- `if (!node) return;` — base case handling empty trees and missing children.
- `df(node->left); ans.push_back(node->val); df(node->right);` — enforces the strict Left -> Root -> Right inorder sequence.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — every node in the tree is visited and pushed into `ans` exactly once.
- **Space Complexity:** `O(h)` auxiliary space for the recursion call stack, where `h` is the tree height (`O(log n)` for a balanced tree, `O(n)` worst case for a skewed chain), plus `O(n)` for the output vector `ans`.

## J. Key Learnings

- **Main DSA concept:** Depth-First Search (DFS) tree traversal — specifically Inorder (Left, Root, Right).
- **Key observation:** In a Binary Search Tree (BST), inorder traversal *always* visits values in strictly ascending sorted order.
- **Common mistakes:**
  - Mixing up Preorder (`Root, Left, Right`), Inorder (`Left, Root, Right`), and Postorder (`Left, Right, Root`).
  - Forgetting the `if (!node) return;` null check, causing a null-pointer dereference.
  - Using `std::function` in performance-critical loops without realizing a normal helper function is slightly lighter weight.
- **When to reuse this pattern:** Validating/recovering BSTs, finding the `k`-th smallest element in a BST, converting a BST to a sorted list/array.
- **Similar problems:** [Validate Binary Search Tree](https://leetcode.com/problems/validate-binary-search-tree/) (Medium), [Binary Tree Preorder Traversal](https://leetcode.com/problems/binary-tree-preorder-traversal/) (Easy), [Binary Tree Postorder Traversal](https://leetcode.com/problems/binary-tree-postorder-traversal/) (Easy), [Binary Search Tree Iterator](https://leetcode.com/problems/binary-search-tree-iterator/) (Medium).
