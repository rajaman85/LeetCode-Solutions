# 98. Validate Binary Search Tree

## A. Problem Overview

- **Problem #:** 98
- **Title:** Validate Binary Search Tree
- **Difficulty:** Medium
- **Topics & Patterns:** Tree, Depth-First Search, Binary Search Tree, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/validate-binary-search-tree/](https://leetcode.com/problems/validate-binary-search-tree/)
- **C++ Solution:** [0098-validate-binary-search-tree.cpp](./0098-validate-binary-search-tree.cpp)
- **Interactive Visualization:** [visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** The `root` of a binary tree containing at least 1 node, where node values span the full 32-bit signed integer range (`-2^31` to `2^31 - 1`).
- **What to find?** Whether the tree satisfies the **strict Binary Search Tree (BST)** property everywhere.
- **Conditions:**
  - Every node in a node's **left subtree** (not just its direct left child!) must be **strictly less** (`<`) than the node's value.
  - Every node in a node's **right subtree** (not just its direct right child!) must be **strictly greater** (`>`) than the node's value.
  - Duplicate values are **not allowed**.
- **Expected output?** `true` if the entire tree is a valid BST, `false` otherwise.

## C. Examples

### Example 1

```text
Input: root = [2,1,3]
Output: true
```

`1 < 2 < 3`, so both subtrees satisfy the strict BST ordering.

### Example 2

```text
Input: root = [5,1,4,null,null,3,6]
Output: false
Explanation: The root node's value is 5 but its right child's value is 4.
```

Because `4` is in the right subtree of `5`, it must satisfy `4 > 5`, which fails immediately.

### Constraints

- The number of nodes in the tree is in the range `[1, 10^(4)]`.
- `-2^(31) <= Node.val <= 2^(31) - 1`

## D. Brute Force Approach

For every node in the tree:
1. Scan its entire left subtree to verify every value is `< node->val`.
2. Scan its entire right subtree to verify every value is `> node->val`.
3. Recurse on both children.

- **Time Complexity:** `O(n^2)` in the worst case (skewed tree, because lower nodes are re-scanned by every ancestor).
- **Space Complexity:** `O(h)` call stack.
- **Why optimize?** Instead of repeatedly scanning subtrees upward, we can pass the valid ancestor range `(low, high)` **downward** in a single `O(n)` pass.

## E. Optimized Approach

The submitted solution uses **Top-Down DFS with Strict Range Bounds `(low, high)`**:

- **Main observation:** Every ancestor constrains the allowed values of its descendants:
  - Moving **left** from `root` tightens the **upper bound**: `(low, root->val)`.
  - Moving **right** from `root` tightens the **lower bound**: `(root->val, high)`.
- **Why `long long` (`LLONG_MIN`, `LLONG_MAX`)?** Because `Node.val` can legally equal `INT_MIN` (`-2^31`) or `INT_MAX` (`2^31 - 1`). Using 32-bit `int` sentinels would falsely reject a single-node tree `[INT_MIN]` or `[INT_MAX]` under strict `<=` / `>=` comparisons! Using 64-bit `long long` guarantees `LLONG_MIN < INT_MIN` and `INT_MAX < LLONG_MAX`.
- **Data structures:** Just the recursion call stack — no extra arrays or hash sets.
- **Alternative approach:** Inorder DFS checking `prev->val < curr->val` (strictly increasing) also runs in `O(n)` time and `O(h)` space.
- **Beginner intuition:** Imagine passing a pair of guardrails `(low, high)` down from the root. At every node, ask: "Am I strictly between my guardrails?" Then pass narrower guardrails to your left and right children.

## F. Step-by-Step Dry Run

Trace with **Example 2:** `root = [5, 1, 4, null, null, 3, 6]`.

| Step | Call | Allowed Range `(low, high)` | Check `low < val < high` | Result |
| --- | --- | --- | --- | --- |
| 1 | `check(5, -∞, +∞)` | `(-∞, +∞)` | `-∞ < 5 < +∞` (PASS) | check left & right |
| 2 | `check(1, -∞, 5)` | `(-∞, 5)` | `-∞ < 1 < 5` (PASS) | check children of `1` |
| 3 | `check(null, -∞, 1)` | `(-∞, 1)` | empty node | `true` |
| 4 | `check(null, 1, 5)` | `(1, 5)` | empty node | `true` |
| 5 | `check(1)` returns | — | `true && true` | `true` |
| 6 | `check(4, 5, +∞)` | `(5, +∞)` | **`4 <= 5` (FAIL!)** | **`false`** |
| 7 | `check(5)` returns | — | `true && false` | **`false`** |

Because `&&` short-circuits, nodes `3` and `6` under `4` are never even visited once `4` violates `val > 5`.

## G. Visual Explanation

[Open interactive visualization](./visualization.html)

```mermaid
flowchart TD
    N5["5  |  (-∞, +∞)  PASS"] --> N1["1  |  (-∞, 5)  PASS"]
    N5 --> N4["4  |  (5, +∞)  FAIL: 4 <= 5"]
    N4 -. "pruned" .-> N3["3  (unvisited)"]
    N4 -. "pruned" .-> N6["6  (unvisited)"]
```

Each node displays its inherited strict open interval `(low, high)`. Node `4` fails immediately because it sits in the right subtree of `5` yet `4 <= 5`, so its children `3` and `6` are short-circuited away.

## H. C++ Solution

```cpp
/*
 * Problem: 98. Validate Binary Search Tree
 * Difficulty: Medium
 * Primary Topic: Trees
 * Approach: Recursive DFS enforcing strict (low, high) value bounds
 * Time Complexity: O(n)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/validate-binary-search-tree/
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
    bool check(TreeNode* root, long long low, long long high) {
        if (!root)
            return true;

        if (root->val <= low || root->val >= high)
            return false;

        return check(root->left, low, root->val) &&
               check(root->right, root->val, high);
    }

    bool isValidBST(TreeNode* root) {
        return check(root, LLONG_MIN, LLONG_MAX);
    }
};
```

- `if (!root) return true;` — an empty subtree is vacuously a valid BST.
- `if (root->val <= low || root->val >= high) return false;` — enforces strict inequality (rejects both out-of-range values and duplicates).
- `check(root->left, low, root->val)` — left subtree inherits `low` and gets a tighter upper bound `root->val`.
- `check(root->right, root->val, high)` — right subtree gets a tighter lower bound `root->val` and inherits `high`.
- `LLONG_MIN, LLONG_MAX` — 64-bit bounds safely cover the entire 32-bit `int` domain `[INT_MIN, INT_MAX]`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — every node is visited at most once (and invalid trees can exit even earlier via `&&` short-circuiting).
- **Space Complexity:** `O(h)` — recursion stack depth equals tree height `h` (`O(log n)` for balanced trees, `O(n)` worst case for a skewed chain).

## J. Key Learnings

- **Main DSA concept:** Top-down DFS invariant propagation (`(low, high)` bounds) on trees.
- **Key observation:** BST validity is a *global subtree* constraint, not a *local parent-child* constraint.
- **Common mistakes:**
  - Checking only `root->left->val < root->val < root->right->val` — fails on trees like `[5, 4, 6, null, null, 3, 7]`, where `3` is valid under `6` locally yet violates `3 > 5` globally.
  - Using `INT_MIN` / `INT_MAX` instead of `LLONG_MIN` / `LLONG_MAX` (or `TreeNode* low, high` pointers), causing false failures when node values equal `INT_MIN` or `INT_MAX`.
  - Using `<` / `>` instead of `<=` / `>=`, accidentally accepting duplicate values.
- **When to reuse this pattern:** Verifying BST properties, reconstructing a BST from preorder traversal (LeetCode 1008), range queries/pruning on BSTs.
- **Similar problems:** [Binary Tree Inorder Traversal](https://leetcode.com/problems/binary-tree-inorder-traversal/) (Easy), [Find Mode in Binary Search Tree](https://leetcode.com/problems/find-mode-in-binary-search-tree/) (Easy), Recover Binary Search Tree (LeetCode 99).
