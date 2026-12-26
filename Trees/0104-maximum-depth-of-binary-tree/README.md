# 104. Maximum Depth of Binary Tree

## A. Problem Overview

- **Problem #:** 104
- **Title:** Maximum Depth of Binary Tree
- **Difficulty:** Easy
- **Topics & Patterns:** Tree, Depth-First Search, Breadth-First Search, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/maximum-depth-of-binary-tree/](https://leetcode.com/problems/maximum-depth-of-binary-tree/)
- **C++ Solution:** [0104-maximum-depth-of-binary-tree.cpp](./0104-maximum-depth-of-binary-tree.cpp)

## B. Understand the Problem

- **What is given?** The `root` pointer of a binary tree (may be `nullptr`).
- **What to find?** The **maximum depth** (height in node count) of the tree.
- **Conditions:** Maximum depth is the number of **nodes** along the longest root-to-leaf path. An empty tree has depth `0`; a single node has depth `1`.
- **Expected output?** A non-negative integer.

## C. Examples

### Example 1

```text
Input: root = [3,9,20,null,null,15,7]
Output: 3
```

Longest paths are `3 -> 20 -> 15` and `3 -> 20 -> 7`, each containing `3` nodes.

### Example 2

```text
Input: root = [1,null,2]
Output: 2
```

Path `1 -> 2` contains `2` nodes.

### Constraints

- The number of nodes in the tree is in the range `[0, 10^(4)]`.
- `-100 <= Node.val <= 100`

## D. Brute Force Approach

Every valid solution must inspect every node at least once (any unvisited node could start a deeper branch), so `O(n)` is already the optimal time bound. An alternative to DFS is **BFS level-order traversal**, counting how many levels are dequeued before the queue becomes empty (`O(n)` time, `O(w)` space where `w` is maximum tree width).

## E. Optimized Approach

The submitted solution uses **Bottom-Up Recursive DFS**:

- **Main observation:** The maximum depth of a tree rooted at `root` is simply `1` (for `root` itself) plus the deeper of its left and right subtrees:
  ```text
  maxDepth(root) = 1 + max(maxDepth(root->left), maxDepth(root->right))
  ```
- **Base case:** An empty subtree (`root == nullptr`) contributes depth `0`.
- **Data structures:** Only the recursion call stack (`O(h)` space).
- **Beginner intuition:** Ask your left child "how deep is your subtree?" and your right child "how deep is yours?". Take the larger answer and add `1` for yourself.

## F. Step-by-Step Dry Run

Trace with **Example 1:** `root = [3, 9, 20, null, null, 15, 7]` (postorder return values).

| Call | `l = maxDepth(left)` | `r = maxDepth(right)` | Returned `1 + max(l, r)` |
| --- | --- | --- | --- |
| `maxDepth(null)` | — | — | `0` |
| `maxDepth(9)` | `0` | `0` | `1 + max(0, 0) = 1` |
| `maxDepth(15)` | `0` | `0` | `1 + max(0, 0) = 1` |
| `maxDepth(7)` | `0` | `0` | `1 + max(0, 0) = 1` |
| `maxDepth(20)` | `1` (from `15`) | `1` (from `7`) | `1 + max(1, 1) = 2` |
| `maxDepth(3)` | `1` (from `9`) | `2` (from `20`) | **`1 + max(1, 2) = 3`** |

Final answer returned: **`3`**.

## G. Visual Explanation

```mermaid
flowchart TD
    N3["3  -> returns 1 + max(1, 2) = 3"] --> N9["9  -> returns 1"]
    N3 --> N20["20 -> returns 1 + max(1, 1) = 2"]
    N20 --> N15["15 -> returns 1"]
    N20 --> N7["7  -> returns 1"]
```

Values bubble upward from the leaves (`1`) through node `20` (`2`) to the root `3` (`3`), cleanly demonstrating bottom-up tree recursion.

## H. C++ Solution

```cpp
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
```

- `if (root == nullptr) return 0;` — base case so empty trees return `0` and leaves compute `1 + max(0, 0) = 1`.
- `l = maxDepth(root->left); r = maxDepth(root->right);` — recursively computes heights of both subtrees.
- `return 1 + max(l, r);` — counts the current node plus the deeper child subtree.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — every node is visited exactly once.
- **Space Complexity:** `O(h)` — recursion call stack depth equals tree height `h` (`O(log n)` balanced, `O(n)` worst-case skewed tree).

## J. Key Learnings

- **Main DSA concept:** Bottom-up (postorder) recursive tree DFS.
- **Key observation:** Many tree metrics (height, diameter, balanced check, sum) follow the exact same template: compute answer for `left` and `right`, then combine them at `root`.
- **Common mistakes:**
  - Confusing node-count depth (`1` for a single node) with edge-count height (`0` for a single node).
  - Forgetting `if (root == nullptr) return 0;` for empty trees or missing children.
  - Calling `maxDepth(left)` / `maxDepth(right)` multiple times in one function (always save into `l` and `r`, as done here!).
- **When to reuse this pattern:** Balanced Binary Tree, Diameter of Binary Tree, Minimum Depth of Binary Tree, Max Depth of N-ary Tree.
- **Similar problems:** [Balanced Binary Tree](https://leetcode.com/problems/balanced-binary-tree/) (Easy), [Minimum Depth of Binary Tree](https://leetcode.com/problems/minimum-depth-of-binary-tree/) (Easy), [Maximum Depth of N-ary Tree](https://leetcode.com/problems/maximum-depth-of-n-ary-tree/) (Easy), [Time Needed to Inform All Employees](https://leetcode.com/problems/time-needed-to-inform-all-employees/) (Medium).
