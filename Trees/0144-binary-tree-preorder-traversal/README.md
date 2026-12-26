# 144. Binary Tree Preorder Traversal

## A. Problem Overview

- **Problem Number:** 144
- **Title:** Binary Tree Preorder Traversal
- **Difficulty:** Easy
- **Topics & Patterns:** Stack, Tree, Depth-First Search, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/binary-tree-preorder-traversal/](https://leetcode.com/problems/binary-tree-preorder-traversal/)
- **C++ Solution:** [0144-binary-tree-preorder-traversal.cpp](./0144-binary-tree-preorder-traversal.cpp)

## B. Understand the Problem

- **What is given?** The `root` pointer of a binary tree (which may be `nullptr`).
- **What do we need to find?** The values of all nodes listed in **preorder** sequence.
- **Conditions:** Preorder always visits nodes in the order **Root -> Left Subtree -> Right Subtree** recursively for every node.
- **Expected output:** A `vector<int>` containing the visited node values (empty vector if `root` is null).

## C. Examples

### Example 1

```
Input: root = [1,null,2,3]
Output: [1,2,3]
```

- **Why:** Start at root `1`, its left is null, go right to `2`, then go left to `3`. Order: `1, 2, 3`.

### Example 2

```
Input: root = [1,2,3,4,5,null,8,null,null,6,7,9]
Output: [1,2,4,5,6,7,3,8,9]
```

- **Why:** Visit `1`, finish its entire left subtree (`2`, then `4`, then `5`, `6`, `7`), and finally visit its right subtree (`3`, then `8`, then `9`).

### Example 3

```
Input: root = []
Output: []
```

- **Why:** An empty tree has no nodes to visit.

### Example 4

```
Input: root = [1]
Output: [1]
```

- **Why:** A single-node tree visits just the root.

### Constraints

- The number of nodes in the tree is in the range `[0, 100]`.
- `-100 <= Node.val <= 100`
- **Follow up:** Recursive solution is trivial, could you do it iteratively?

## D. Brute Force Approach

Tree traversal itself requires visiting every node at least once, so there is no separate higher-complexity brute-force algorithm — the direct recursive definition of preorder traversal is already optimal in time (`O(n)`).

## E. Optimized Approach

The submitted solution implements **recursive DFS preorder traversal** using a `std::function` lambda that captures the result vector `ans` by reference.

- **Main observation:** The definition of preorder maps line-for-line to three statements:
  1. Record `node->val`
  2. Recurse on `node->left`
  3. Recurse on `node->right`
- **Data structures:** `vector<int> ans` for output and the recursion call stack to remember right subtrees while diving left.
- **Why it works:** The call stack automatically processes the entire left subtree of a node before resuming at that node's right child.
- **Note on alternatives & submitted code:**
  - The follow-up asks for an **iterative** approach: push `root` onto an explicit `stack<TreeNode*>`, pop a node, record its value, then push `right` before `left` (so `left` is popped first). Time is still `O(n)` and space is `O(h)`.
  - A **Morris traversal** achieves `O(1)` auxiliary space by temporarily threading predecessors, at the cost of temporarily modifying tree pointers.
  - Using `std::function` inside the function works cleanly here, though a private helper member function avoids minor type-erasure overhead.

## F. Step-by-Step Dry Run

Tracing **Example 2:** `root = [1, 2, 3, 4, 5, null, 8, null, null, 6, 7, 9]`

| Step | Current Call | Action | `ans` After Step | Active Call Stack (bottom -> top) |
|------|--------------|--------|------------------|-----------------------------------|
| 1 | `df(1)` | Push `1`, recurse left `df(2)` | `[1]` | `1` |
| 2 | `df(2)` | Push `2`, recurse left `df(4)` | `[1, 2]` | `1 -> 2` |
| 3 | `df(4)` | Push `4`, left/right are null, return | `[1, 2, 4]` | `1 -> 2 -> 4` |
| 4 | `df(5)` | Push `5`, recurse left `df(6)` | `[1, 2, 4, 5]` | `1 -> 2 -> 5` |
| 5 | `df(6)` | Push `6`, left/right are null, return | `[1, 2, 4, 5, 6]` | `1 -> 2 -> 5 -> 6` |
| 6 | `df(7)` | Push `7`, left/right are null, return | `[1, 2, 4, 5, 6, 7]` | `1 -> 2 -> 5 -> 7` |
| 7 | `df(3)` | Push `3`, left is null, recurse right `df(8)` | `[1, 2, 4, 5, 6, 7, 3]` | `1 -> 3` |
| 8 | `df(8)` | Push `8`, recurse left `df(9)` | `[1, 2, 4, 5, 6, 7, 3, 8]` | `1 -> 3 -> 8` |
| 9 | `df(9)` | Push `9`, left/right are null, return | `[1, 2, 4, 5, 6, 7, 3, 8, 9]` | `1 -> 3 -> 8 -> 9` |

Final output: `[1, 2, 4, 5, 6, 7, 3, 8, 9]`.

## G. Visual Explanation

```mermaid
flowchart TD
    N1["1 (visit 1st)"]
    N2["2 (visit 2nd)"]
    N3["3 (visit 7th)"]
    N4["4 (visit 3rd)"]
    N5["5 (visit 4th)"]
    N6["6 (visit 5th)"]
    N7["7 (visit 6th)"]
    N8["8 (visit 8th)"]
    N9["9 (visit 9th)"]

    N1 --> N2
    N1 --> N3
    N2 --> N4
    N2 --> N5
    N5 --> N6
    N5 --> N7
    N3 --> N8
    N8 --> N9
```

Preorder records each node the moment recursion **first enters** it, before diving left and then right. This produces `[1, 2, 4, 5, 6, 7, 3, 8, 9]`.

## H. C++ Solution

```cpp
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
```

### Code Breakdown

- `vector<int> ans;` — Holds the traversal order to be returned.
- `function<void (TreeNode*)> df = [&](TreeNode* node)` — Recursive lambda capturing `ans` and itself by reference (`[&]`).
- `if (!node) return;` — Base case for empty trees or missing children.
- `ans.push_back(node->val);` — Visit the **root** first.
- `df(node->left);` then `df(node->right);` — Recursively traverse the left subtree, then the right subtree.
- `df(root); return ans;` — Starts DFS at the root and returns the collected values.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — Every node is entered once and appended to `ans` in `O(1)` amortized time.
- **Space Complexity:** `O(h)` auxiliary space for the recursion stack, where `h` is the tree height (`O(log n)` balanced, `O(n)` skewed). Counting the output vector `ans`, total space is `O(n)`.

## J. Key Learnings

- **Main DSA concept:** Depth-First Search (DFS) preorder traversal (**Root -> Left -> Right**).
- **Key observation:** The only difference between preorder, inorder, and postorder DFS is *when* you record `node->val` relative to the two recursive calls.
- **Common mistakes:**
  - Forgetting the `if (!node) return;` null check.
  - In the iterative stack version, pushing `left` before `right` (which reverses the order because a stack is LIFO).
- **When to reuse this pattern:** Copying/cloning a tree, serializing a tree (e.g., with null markers), or passing parent state top-down to children.
- **Similar problems:**
  - [Binary Tree Inorder Traversal](https://leetcode.com/problems/binary-tree-inorder-traversal/) (Easy)
  - [Binary Tree Postorder Traversal](https://leetcode.com/problems/binary-tree-postorder-traversal/) (Easy)
  - [Verify Preorder Sequence in Binary Search Tree](https://leetcode.com/problems/verify-preorder-sequence-in-binary-search-tree/) (Medium)
  - [N-ary Tree Preorder Traversal](https://leetcode.com/problems/n-ary-tree-preorder-traversal/) (Easy)
  - [Kth Largest Sum in a Binary Tree](https://leetcode.com/problems/kth-largest-sum-in-a-binary-tree/) (Medium)
