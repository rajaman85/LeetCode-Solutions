# 100. Same Tree

## A. Problem Overview

- **Problem #:** 100
- **Title:** Same Tree
- **Difficulty:** Easy
- **Topics & Patterns:** Tree, Depth-First Search, Breadth-First Search, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/same-tree/](https://leetcode.com/problems/same-tree/)
- **C++ Solution:** [0100-same-tree.cpp](./0100-same-tree.cpp)

## B. Understand the Problem

- **What is given?** The root pointers `p` and `q` of two binary trees (either or both may be `nullptr`).
- **What to find?** Whether the two trees are completely identical.
- **Conditions:** Two trees are the *same* if and only if:
  1. They have the exact same **structure** (every node's left/right presence matches).
  2. Every pair of corresponding nodes has the exact same **value**.
- **Expected output?** `true` if identical, `false` otherwise.

## C. Examples

### Example 1

```text
Input: p = [1,2,3], q = [1,2,3]
Output: true
```

Both trees have root `1`, left child `2`, and right child `3`.

### Example 2

```text
Input: p = [1,2], q = [1,null,2]
Output: false
```

Values `[1, 2]` appear in both, but `2` is a **left** child in `p` and a **right** child in `q` — structures differ.

### Example 3

```text
Input: p = [1,2,1], q = [1,1,2]
Output: false
```

Structures match, but the left and right child values are swapped (`2 != 1`).

### Constraints

- The number of nodes in both trees is in the range `[0, 100]`.
- `-10^(4) <= Node.val <= 10^(4)`

## D. Brute Force Approach

Serializing both trees into level-order arrays (including explicit `null` markers) and comparing the arrays element by element takes `O(n)` time and `O(n)` extra space. Comparing the trees directly in lockstep avoids allocating any extra arrays and stops immediately at the first mismatch.

## E. Optimized Approach

The submitted solution uses **Simultaneous Recursive DFS**:

- **Main observation:** Two trees rooted at `p` and `q` are identical if and only if their roots match *and* their left subtrees are identical *and* their right subtrees are identical.
- **Three clean base/mismatch checks:**
  1. `!p && !q` -> both are empty -> `true`.
  2. `!p || !q` -> exactly one is empty (structural mismatch) -> `false`.
  3. `p->val != q->val` -> values differ -> `false`.
- **Recursive step:** Return `isSameTree(p->left, q->left) && isSameTree(p->right, q->right)`.
- **Data structures:** Only the recursion call stack (`O(h)` space).
- **Beginner intuition:** Walk both trees at the exact same pace, pointing one finger at tree `p` and the other at tree `q`. If your fingers ever disagree on "empty vs. non-empty" or on the number, return `false` immediately.

## F. Step-by-Step Dry Run

Trace with **Example 2:** `p = [1, 2]`, `q = [1, null, 2]`.

| Step | Call | `!p && !q`? | `!p || !q`? | Values Equal? | Action / Return |
| --- | --- | --- | --- | --- | --- |
| 1 | `isSameTree(1, 1)` | false | false | `1 == 1` (yes) | calls left `(p->left=2, q->left=null)` |
| 2 | `isSameTree(2, null)` | false | **true** | — | returns **`false`** |
| 3 | `isSameTree(1, 1)` | — | — | — | short-circuits `&&`, returns **`false`** |

The right subtree `(null, 2)` is never even traversed because the left subtree already exposed the structural mismatch.

## G. Visual Explanation

```mermaid
flowchart TD
    R["Compare (p=1, q=1): equal"] --> L["Compare (p=2, q=null): mismatch!"]
    R -. "skipped by &&" .-> RT["Compare (p=null, q=2)"]
    L --> F["Return false"]
```

Checking left subtrees first immediately flags `p = 2` vs `q = null`, short-circuiting the right-subtree comparison.

## H. C++ Solution

```cpp
/*
 * Problem: 100. Same Tree
 * Difficulty: Easy
 * Primary Topic: Trees
 * Approach: Recursive DFS comparing node values and subtrees
 * Time Complexity: O(n)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/same-tree/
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
    bool isSameTree(TreeNode* p, TreeNode* q) {
        if(!p && !q) return true;
        if(!p || !q) return false;

        if(p->val != q->val) return false;
        return isSameTree(p->left,q->left ) && isSameTree(p->right ,q->right);
    }
};
```

- `if (!p && !q) return true;` — must come *before* `!p || !q` so two matching `nullptr` branches succeed.
- `if (!p || !q) return false;` — catches structural mismatches (one tree has a node where the other has `nullptr`).
- `if (p->val != q->val) return false;` — catches value mismatches before descending further.
- `return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);` — verifies both subtrees recursively with short-circuiting.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` where `n = min(|p|, |q|)` — in the worst case (identical trees), every pair of corresponding nodes is visited once; mismatched trees stop early.
- **Space Complexity:** `O(h)` where `h` is the height of the smaller tree (`O(log n)` balanced, `O(n)` worst-case skewed) for the recursion call stack.

## J. Key Learnings

- **Main DSA concept:** Structural + value comparison via synchronized tree DFS.
- **Key observation:** The order of base checks (`both null` -> `one null` -> `val != val`) handles every possible null combination safely without extra `if` nesting.
- **Common mistakes:**
  - Checking `p->val != q->val` before verifying neither pointer is `nullptr` (null dereference crash).
  - Putting `if (!p || !q) return false;` before `if (!p && !q) return true;` (always returns `false` on leaves!).
  - Comparing only preorder/inorder lists without `null` markers (fails on structural differences like Example 2).
- **When to reuse this pattern:** Symmetric Tree (compare `left` with `right`), Subtree of Another Tree (call `isSameTree` at candidate roots), Merge Two Binary Trees.
- **Similar problems:** Symmetric Tree (LeetCode 101), Subtree of Another Tree (LeetCode 572), Invert Binary Tree (LeetCode 226).
