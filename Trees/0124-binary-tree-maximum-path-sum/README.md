# 124. Binary Tree Maximum Path Sum

## A. Problem Overview

- **Problem Number:** 124
- **Title:** Binary Tree Maximum Path Sum
- **Difficulty:** Hard
- **Topics & Patterns:** Dynamic Programming, Tree, Depth-First Search, Binary Tree, DP on Trees
- **LeetCode URL:** [https://leetcode.com/problems/binary-tree-maximum-path-sum/](https://leetcode.com/problems/binary-tree-maximum-path-sum/)
- **C++ Solution:** [0124-binary-tree-maximum-path-sum.cpp](./0124-binary-tree-maximum-path-sum.cpp)
- **Interactive Visualization:** [visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** The `root` of a binary tree where each node holds an integer value (positive, zero, or negative).
- **What do we need to find?** The largest possible sum of node values along any **non-empty path** in the tree.
- **Conditions:**
  - A path is a sequence of connected nodes where adjacent nodes share an edge.
  - Each node can appear at most once in the path (no revisiting or backtracking up and down the same edge).
  - The path does **not** have to start at the root, end at a leaf, or pass through the root.
  - A single node by itself is a valid path (important when all node values are negative!).
- **Expected output:** A single integer representing the maximum path sum.

## C. Examples

### Example 1

```
Input: root = [1,2,3]
Output: 6
Explanation: The optimal path is 2 -> 1 -> 3 with a path sum of 2 + 1 + 3 = 6.
```

- **Why:** Starting at `2`, going up through `1`, and down to `3` includes all three positive nodes without repeating any node.

### Example 2

```
Input: root = [-10,9,20,null,null,15,7]
Output: 42
Explanation: The optimal path is 15 -> 20 -> 7 with a path sum of 15 + 20 + 7 = 42.
```

- **Why:** Passing through `-10` would reduce the sum, even if we include `9` (since `-10 + 9 = -1 < 0`). The best path stays inside the subtree rooted at `20`.

### Constraints

- The number of nodes in the tree is in the range `[1, 3 * 10^(4)]`.
- `-1000 <= Node.val <= 1000`

## D. Brute Force Approach

1. Treat every node in the tree as a potential starting point (or highest turning point) of a path.
2. Run a DFS from every node to enumerate all simple paths reaching other nodes, tracking each path's sum.
3. Return the global maximum sum observed across all non-empty paths.

- **Time Complexity:** `O(n^2)` (there are `O(n^2)` distinct pairs of nodes defining a unique path in a tree, and exploring paths from every node repeats work across subtrees).
- **Space Complexity:** `O(n)` for the DFS recursion stack in the worst case (skewed tree).
- **Why optimization is needed:** With up to `3 * 10^4` nodes, `O(n^2)` is roughly `9 * 10^8` operations and risks Time Limit Exceeded. We also recompute subtree downward sums over and over.

## E. Optimized Approach

This solution uses **post-order DFS (DP on Trees)** so every node is visited once.

- **Main observation:** Every path in a binary tree has a single **highest node** (its lowest common ancestor). At that node, the path can bend from the left subtree, through the node, into the right subtree.
  - **Arch (split) path through `root`:** `root->val + left + right`. This can update the global answer `ans`, **but** it cannot be extended upward to `root`'s parent (because a valid path cannot branch into both children and also go up to the parent).
  - **Straight (extendable) gain returned to parent:** `root->val + max(left, right)`. Only the single better downward branch may be passed upward.
- **Why clamp child contributions with `max(0, ...)`?** If a subtree's best downward path is negative, taking it only hurts the sum. Clamping to `0` means "skip that child completely."
- **Data structures:** Just the implicit recursion call stack plus a member variable `ans` initialized to `INT_MIN` (not `0`, so all-negative trees still return the least-negative node value).
- **Beginner intuition:** Imagine each node answers two questions after asking its left and right children:
  1. *"If the winning path peaks right here at me, what is its sum?"* -> update `ans`.
  2. *"If my parent wants to attach me to its path, what is the best single-branch sum I can offer?"* -> return `root->val + max(left, right)`.
- **Note on submitted code:** `ans` is stored as a class member initialized to `INT_MIN`. That works cleanly when LeetCode creates a new `Solution` object per test case, though resetting `ans = INT_MIN;` inside `maxPathSum` is safer if the same instance is reused.

## F. Step-by-Step Dry Run

Tracing **Example 2:** `root = [-10, 9, 20, null, null, 15, 7]` (tree: `-10` has left `9` and right `20`; `20` has left `15` and right `7`).

Initial state: `ans = INT_MIN (-2147483648)`

| Step | Node | Raw `solve(left)` | Clamped `left` | Raw `solve(right)` | Clamped `right` | Arch `val + left + right` | Updated `ans` | Returned `val + max(left, right)` |
|------|------|-------------------|----------------|--------------------|-----------------|---------------------------|---------------|-----------------------------------|
| 1 | `9` | `0` (null) | `0` | `0` (null) | `0` | `9 + 0 + 0 = 9` | `9` | `9 + 0 = 9` |
| 2 | `15` | `0` (null) | `0` | `0` (null) | `0` | `15 + 0 + 0 = 15` | `15` | `15 + 0 = 15` |
| 3 | `7` | `0` (null) | `0` | `0` (null) | `0` | `7 + 0 + 0 = 7` | `15` | `7 + 0 = 7` |
| 4 | `20` | `15` | `15` | `7` | `7` | `20 + 15 + 7 = 42` | `42` | `20 + 15 = 35` |
| 5 | `-10` | `9` | `9` | `35` | `35` | `-10 + 9 + 35 = 34` | `42` | `-10 + 35 = 25` |

Final return value: `ans = 42` (from the path `15 -> 20 -> 7`).

## G. Visual Explanation

```mermaid
flowchart TD
    A["solve(-10): val = -10, L = 9, R = 35 | arch = 34 | return 25"]
    B["solve(9): val = 9, L = 0, R = 0 | arch = 9 | return 9"]
    C["solve(20): val = 20, L = 15, R = 7 | arch = 42 (BEST) | return 35"]
    D["solve(15): val = 15, L = 0, R = 0 | arch = 15 | return 15"]
    E["solve(7): val = 7, L = 0, R = 0 | arch = 7 | return 7"]

    A -->|"returns 9"| B
    A -->|"returns 35"| C
    C -->|"returns 15"| D
    C -->|"returns 7"| E
```

Each node receives the best downward single-branch sum from its left and right children (clamped at `0`), checks whether the arch `val + left + right` beats `ans`, and returns only its best single branch `val + max(left, right)` upward. At node `20`, the arch `15 + 20 + 7 = 42` wins.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 124. Binary Tree Maximum Path Sum
 * Difficulty: Hard
 * Primary Topic: Trees
 * Approach: Post-order DFS updating global maximum path sum
 * Time Complexity: O(n)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/binary-tree-maximum-path-sum/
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
    int ans = INT_MIN;

    int solve(TreeNode* root) {
        if (!root) return 0;

        int left = max(0, solve(root->left));
        int right = max(0, solve(root->right));

        ans = max(ans, root->val + left + right);

        return root->val + max(left, right);
    }

    int maxPathSum(TreeNode* root) {
        solve(root);
        return ans;
    }
};
```

### Code Breakdown

- `int ans = INT_MIN;` — Stores the global maximum path sum. Starting at `INT_MIN` ensures all-negative trees work properly.
- `if (!root) return 0;` — Null nodes contribute `0` to any path sum.
- `int left = max(0, solve(root->left));` and `int right = max(0, solve(root->right));` — Compute best downward path sums from each child, discarding negative branches.
- `ans = max(ans, root->val + left + right);` — Evaluate the path that bends at the current node (combining both sides) and update the global best.
- `return root->val + max(left, right);` — Return the best single-branch downward sum so the parent can legally extend it.
- `maxPathSum` invokes `solve(root)` and returns `ans`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — Every node in the tree is visited exactly once during the post-order DFS, doing `O(1)` work per node.
- **Space Complexity:** `O(h)` — Used by the recursion call stack, where `h` is the height of the tree (`O(log n)` for a balanced tree, `O(n)` in the worst case for a skewed tree).

## J. Key Learnings

- **Main DSA concept:** Post-order DFS / DP on Trees where the **answer updated at a node** differs from the **value returned to its parent**.
- **Key observation:** Any tree path splits at most once (at its highest node). Clamping negative child gains to `0` avoids wasting effort on paths that decrease the sum.
- **Common mistakes:**
  - Initializing `ans = 0` instead of `INT_MIN` (fails on single-node negative trees like `[-3]`).
  - Returning `root->val + left + right` to the parent (illegal because it creates a forked path).
  - Forgetting `max(0, ...)` and accidentally including negative subtrees.
  - Reusing the same `Solution` instance without resetting `ans = INT_MIN`.
- **When to reuse this pattern:** Whenever a tree problem asks for an optimal path that can start and end at any two nodes (e.g., diameter, longest univalue path, max path sum).
- **Similar problems:**
  - [Path Sum](https://leetcode.com/problems/path-sum/) (Easy)
  - [Sum Root to Leaf Numbers](https://leetcode.com/problems/sum-root-to-leaf-numbers/) (Medium)
  - [Path Sum IV](https://leetcode.com/problems/path-sum-iv/) (Medium)
  - [Longest Univalue Path](https://leetcode.com/problems/longest-univalue-path/) (Medium)
  - [Diameter of Binary Tree](https://leetcode.com/problems/diameter-of-binary-tree/) (Easy)
