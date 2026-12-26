# 700. Search in a Binary Search Tree

## A. Problem Overview

- **Problem Number:** 700
- **Title:** Search in a Binary Search Tree
- **Difficulty:** Easy
- **Topics & Patterns:** Tree, Binary Search Tree, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/search-in-a-binary-search-tree/](https://leetcode.com/problems/search-in-a-binary-search-tree/)
- **C++ Solution:** [0700-search-in-a-binary-search-tree.cpp](./0700-search-in-a-binary-search-tree.cpp)

## B. Understand the Problem

- **What is given?** The `root` of a Binary Search Tree (BST) and a target integer `val`.
- **What do we need to find?** The node in the BST whose value equals `val`.
- **Conditions:**
  - In a BST, all values in the left subtree are strictly less than `root->val`, and all values in the right subtree are strictly greater than `root->val`.
  - If `val` does not exist in the tree, return `nullptr` (`null`).
- **Expected output:** The `TreeNode*` pointer to the matching node (which represents the subtree rooted at that node), or `nullptr`.

## C. Examples

### Example 1

```
Input: root = [4,2,7,1,3], val = 2
Output: [2,1,3]
```

- **Why:** Starting at `4`, `2 < 4` moves left to node `2`, which matches `val`. Returning node `2` gives the subtree `[2, 1, 3]`.

### Example 2

```
Input: root = [4,2,7,1,3], val = 5
Output: []
```

- **Why:** `5 > 4` goes right to `7`; `5 < 7` goes left to `null`, so `5` is not in the tree.

### Constraints

- The number of nodes in the tree is in the range `[1, 5000]`.
- `1 <= Node.val <= 10^(7)`
- `root` is a binary search tree.
- `1 <= val <= 10^(7)`

## D. Brute Force Approach

Run a full DFS or BFS over the entire binary tree, checking every node until `node->val == val` is found.

- **Time Complexity:** `O(n)` — visits potentially every node, ignoring BST ordering.
- **Space Complexity:** `O(n)` in the worst case for stack/queue.
- **Why optimization is needed:** BST ordering lets us discard an entire half (one subtree) at every step!

## E. Optimized Approach

The submitted solution uses **recursive BST search**.

- **Main observation:** Comparing `val` with `root->val` immediately determines which single branch can possibly contain `val`:
  - If `root == nullptr` or `root->val == val`: return `root`.
  - If `val < root->val`: search only `root->left`.
  - Otherwise (`val > root->val`): search only `root->right`.
- **Data structures:** Only the implicit recursion call stack (no extra containers).
- **Why it works:** Because every step follows strictly downward along one path, it behaves just like binary search on a tree.
- **Iterative alternative (`O(1)` space):** Since the recursive call is in tail position, a simple loop:
  ```cpp
  while (root && root->val != val)
      root = (val < root->val) ? root->left : root->right;
  return root;
  ```
  achieves the exact same `O(h)` time with `O(1)` auxiliary space (no call-stack risk on deep skewed trees).

## F. Step-by-Step Dry Run

Tracing **Example 1** (`val = 2`) and **Example 2** (`val = 5`) on `root = [4, 2, 7, 1, 3]`:

| Case | Step | Current Node | Comparison | Action | Return |
|------|------|--------------|------------|--------|--------|
| Ex 1 (`val = 2`) | 1 | `4` | `2 < 4` | Recurse left to `2` | waits |
| Ex 1 (`val = 2`) | 2 | `2` | `2 == 2` | Match found! | node `2` (`[2, 1, 3]`) |
| Ex 2 (`val = 5`) | 1 | `4` | `5 > 4` | Recurse right to `7` | waits |
| Ex 2 (`val = 5`) | 2 | `7` | `5 < 7` | Recurse left to `nullptr` | waits |
| Ex 2 (`val = 5`) | 3 | `nullptr` | `!root` | Target not found | `nullptr` (`[]`) |

## G. Visual Explanation

```mermaid
flowchart TD
    N4["4: compare val with 4"]
    N2["2: MATCH for val = 2 (return subtree)"]
    N7["7: compare 5 with 7"]
    N1["1"]
    N3["3"]
    NL["nullptr: NOT FOUND for val = 5"]

    N4 -->|"2 < 4 (Ex 1)"| N2
    N4 -->|"5 > 4 (Ex 2)"| N7
    N2 --- N1
    N2 --- N3
    N7 -->|"5 < 7 (Ex 2)"| NL
```

At every node, BST ordering lets us prune an entire subtree and follow just one branch downward until we either match `val` or hit `nullptr`.

## H. C++ Solution

```cpp
/*
 * Problem: 700. Search in a Binary Search Tree
 * Difficulty: Easy
 * Primary Topic: Trees
 * Approach: Recursive BST search branching by value comparison
 * Time Complexity: O(h)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/search-in-a-binary-search-tree/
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
    TreeNode* searchBST(TreeNode* root, int val) {
        if (!root || root->val == val)
            return root;

        if (val < root->val)
            return searchBST(root->left, val);

        return searchBST(root->right, val);
    }
};
```

### Code Breakdown

- `if (!root || root->val == val) return root;` — Handles both the "not found" (`nullptr`) and "found" cases in a single check.
- `if (val < root->val) return searchBST(root->left, val);` — Smaller values can only live in the left subtree.
- `return searchBST(root->right, val);` — Larger values can only live in the right subtree.

## I. Complexity Analysis

- **Time Complexity:** `O(h)` — Visits at most one node per level of the tree (`O(log n)` for a balanced BST, `O(n)` worst-case for a skewed BST).
- **Space Complexity:** `O(h)` — For the recursion call stack. (An iterative `while` loop reduces this to `O(1)`.)

## J. Key Learnings

- **Main DSA concept:** Binary Search Tree (BST) search pruning.
- **Key observation:** In a BST, you never need to explore both subtrees when searching for a single value.
- **Common mistakes:**
  - Checking `root->val == val` before checking `!root` (causes null-pointer dereference).
  - Forgetting `return` in front of recursive calls (`searchBST(root->left, val);` instead of `return searchBST(...);`).
- **When to reuse this pattern:** Fundamental building block for BST lookup, insertion, deletion, floor/ceil queries, and LCA in a BST.
- **Similar problems:**
  - [Closest Binary Search Tree Value](https://leetcode.com/problems/closest-binary-search-tree-value/) (Easy)
  - [Insert into a Binary Search Tree](https://leetcode.com/problems/insert-into-a-binary-search-tree/) (Medium)
  - [Closest Nodes Queries in a Binary Search Tree](https://leetcode.com/problems/closest-nodes-queries-in-a-binary-search-tree/) (Medium)
