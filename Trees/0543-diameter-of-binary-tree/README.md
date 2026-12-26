# 543. Diameter of Binary Tree

## A. Problem Overview

- **Problem Number:** 543
- **Title:** Diameter of Binary Tree
- **Difficulty:** Easy
- **Topics & Patterns:** Tree, Depth-First Search, Binary Tree, DP on Trees
- **LeetCode URL:** [https://leetcode.com/problems/diameter-of-binary-tree/](https://leetcode.com/problems/diameter-of-binary-tree/)
- **C++ Solution:** [0543-diameter-of-binary-tree.cpp](./0543-diameter-of-binary-tree.cpp)
- **Interactive Visualization:** [visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** The `root` of a binary tree.
- **What do we need to find?** The **diameter** of the binary tree — the length of the longest path between **any two nodes**.
- **Conditions:**
  - Path length is measured in **number of edges** (NOT number of nodes!).
  - The longest path may or may not pass through `root`.
  - A single-node tree has diameter `0` (zero edges).
- **Expected output:** A single integer representing the maximum number of edges between any two nodes.

## C. Examples

### Example 1

```
Input: root = [1,2,3,4,5]
Output: 3
Explanation: 3 is the length of the path [4,2,1,3] or [5,2,1,3].
```

- **Why:** Moving `4 -> 2 -> 1 -> 3` crosses `3` edges (same for `5 -> 2 -> 1 -> 3`).

### Example 2

```
Input: root = [1,2]
Output: 1
```

- **Why:** Only one edge connects `1` and `2`.

### Constraints

- The number of nodes in the tree is in the range `[1, 10^(4)]`.
- `-100 <= Node.val <= 100`

## D. Brute Force Approach

1. For every node `u`, compute `height(u->left)` and `height(u->right)` from scratch.
2. The longest path turning at `u` has `height(u->left) + height(u->right)` edges.
3. Return the maximum over all nodes `u`.

- **Time Complexity:** `O(n^2)` in the worst case (skewed tree), because `height()` repeatedly re-traverses lower subtrees.
- **Space Complexity:** `O(h)` for the recursion stack.
- **Why optimization is needed:** We already compute subtree heights during a single bottom-up DFS — recomputing them separately for every node wastes time.

## E. Optimized Approach

The submitted solution uses **single-pass post-order DFS** computing heights bottom-up while updating a global diameter `d`.

- **Main observation:** Define `dpt(node)` as the **height in nodes** (number of nodes on the longest path from `node` down to a leaf; `0` for `nullptr`):
  - `l = dpt(node->left)` equals the number of **edges** going down into the left subtree (including the edge from `node` to `node->left`!).
  - `r = dpt(node->right)` equals the number of **edges** going down into the right subtree (including the edge from `node` to `node->right`!).
  - Therefore, the longest path passing through `node` has exactly **`l + r` edges**!
  - And the value returned to `node`'s parent is `1 + max(l, r)`.
- **Data structures:** Only the recursion stack and a single integer `d` initialized to `0`.
- **Why it works:** Every path in a tree has one unique highest node. Updating `d = max(d, l + r)` at every node checks all possible highest nodes in one `O(n)` pass.
- **Note on submitted code:** `d` is a class member variable not reset inside `diameterOfBinaryTree`. On LeetCode each test case uses a fresh `Solution` object, but resetting `d = 0;` (or passing `d` by reference into `dpt`) makes it reusable across multiple calls.

## F. Step-by-Step Dry Run

Tracing **Example 1:** `root = [1, 2, 3, 4, 5]` (tree: `1` has children `2, 3`; `2` has children `4, 5`).

Initial state: `d = 0`

| Step | Node | `l = dpt(left)` | `r = dpt(right)` | Candidate `l + r` | Updated `d` | Returned `1 + max(l, r)` |
|------|------|-----------------|------------------|-------------------|-------------|--------------------------|
| 1 | `4` | `0` | `0` | `0` | `0` | `1` |
| 2 | `5` | `0` | `0` | `0` | `0` | `1` |
| 3 | `2` | `1` | `1` | `2` | `2` | `2` |
| 4 | `3` | `0` | `0` | `0` | `2` | `1` |
| 5 | `1` | `2` | `1` | `3` | `3` | `3` |

Final return value: `d = 3` (matching path `4 -> 2 -> 1 -> 3` or `5 -> 2 -> 1 -> 3`).

## G. Visual Explanation

```mermaid
flowchart TD
    N1["node 1: l = 2, r = 1 | l+r = 3 (BEST) | ret 3"]
    N2["node 2: l = 1, r = 1 | l+r = 2 | ret 2"]
    N3["node 3: l = 0, r = 0 | l+r = 0 | ret 1"]
    N4["node 4: l = 0, r = 0 | l+r = 0 | ret 1"]
    N5["node 5: l = 0, r = 0 | l+r = 0 | ret 1"]

    N1 -->|"l = 2 edges"| N2
    N1 -->|"r = 1 edge"| N3
    N2 -->|"l = 1 edge"| N4
    N2 -->|"r = 1 edge"| N5
```

Notice how cleanly returning `1 + max(l, r)` measures edges directly: node `2` returns `2` (the two edges `4-2` and `2-1`), node `3` returns `1` (edge `3-1`), so at node `1`, `l + r = 2 + 1 = 3` edges!

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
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
```

### Code Breakdown

- `int d = 0;` — Tracks the longest path length (in edges) found so far.
- `if (!node) return 0;` — A null subtree contributes `0` depth/edges.
- `int l = dpt(node->left); int r = dpt(node->right);` — Get depths (which equal downward edge counts from `node`) of both subtrees.
- `d = max(d, l + r);` — Check if the path bending through `node` beats our best diameter.
- `return 1 + max(l, r);` — Return the tallest single branch extended by the edge to `node`'s parent.
- `diameterOfBinaryTree` triggers `dpt(root)` and returns `d`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — Every node is visited once during the DFS with `O(1)` work per node.
- **Space Complexity:** `O(h)` — Used by the recursion call stack, where `h` is the tree height (`O(log n)` balanced, `O(n)` skewed).

## J. Key Learnings

- **Main DSA concept:** Post-order DFS / DP on Trees (same core pattern as LeetCode 124: update global answer with `left + right`, return `1 + max(left, right)`).
- **Key observation:** Counting nodes in `dpt` gives edge counts to the parent automatically, so `l + r` equals edges without needing `+ 1` or `- 1` adjustments.
- **Common mistakes:**
  - Returning `dpt(root)` instead of `d` (that gives height, not diameter!).
  - Assuming the diameter must pass through `root` (fails when one subtree is much deeper than the other).
  - Off-by-one error returning `l + r + 1` (nodes) instead of `l + r` (edges).
  - Forgetting to reset member variable `d` if reusing the same `Solution` object.
- **When to reuse this pattern:** Any problem asking for the longest path between two nodes in a tree (or generalized tree DP combining left/right branches).
- **Similar problems:**
  - [Diameter of N-Ary Tree](https://leetcode.com/problems/diameter-of-n-ary-tree/) (Medium)
  - [Longest Path With Different Adjacent Characters](https://leetcode.com/problems/longest-path-with-different-adjacent-characters/) (Hard)
  - [Binary Tree Maximum Path Sum](https://leetcode.com/problems/binary-tree-maximum-path-sum/) (Hard)
