# 111. Minimum Depth of Binary Tree

## A. Problem Overview

- **Problem #:** 111
- **Title:** Minimum Depth of Binary Tree
- **Difficulty:** Easy
- **Topics & Patterns:** Tree, Depth-First Search, Breadth-First Search, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/minimum-depth-of-binary-tree/](https://leetcode.com/problems/minimum-depth-of-binary-tree/)
- **C++ Solution:** [0111-minimum-depth-of-binary-tree.cpp](./0111-minimum-depth-of-binary-tree.cpp)

## B. Understand the Problem

- **What is given?** The `root` pointer of a binary tree (may be `nullptr`).
- **What to find?** The **minimum depth** of the tree.
- **Conditions:**
  - Minimum depth is the number of **nodes** along the shortest path from `root` to the nearest **leaf**.
  - **Critical definition:** A *leaf* is a node with **no children** (`left == nullptr && right == nullptr`). A `nullptr` child of a node that still has its other child is *not* a leaf!
  - Empty tree has depth `0`.
- **Expected output?** A non-negative integer.

## C. Examples

### Example 1

```text
Input: root = [3,9,20,null,null,15,7]
Output: 2
```

Nearest leaf is `9`, giving path `3 -> 9` (length `2`).

### Example 2

```text
Input: root = [2,null,3,null,4,null,5,null,6]
Output: 5
```

Every node except `6` has one child, so `6` is the **only** leaf. Path `2 -> 3 -> 4 -> 5 -> 6` has length `5` (not `1`!).

### Constraints

- The number of nodes in the tree is in the range `[0, 10^(5)]`.
- `-1000 <= Node.val <= 1000`

## D. Brute Force Approach

The submitted DFS solution visits every node once (`O(n)` time, `O(h)` space). Note that in a very *unbalanced* tree where one branch ends near the root and another goes 100,000 levels deep, **BFS (level-order traversal)** can be faster in practice because it returns immediately upon hitting the very first leaf (still `O(n)` worst-case time, `O(w)` space).

## E. Optimized Approach

The submitted solution uses **Bottom-Up Recursive DFS with Single-Child Guard**:

- **Main observation (Why `1 + min(l, r)` alone is WRONG!):**
  Suppose node `2` has `left == nullptr` (`l = 0`) and `right = 3` (`r = 4`). Taking `1 + min(0, 4)` would return `1`, pretending `2` is a leaf when it actually has a right child!
- **The clean fix:**
  ```cpp
  if (l == 0 || r == 0) {
      return 1 + l + r;
  }
  return 1 + min(l, r);
  ```
  - If **both** `l == 0 && r == 0` (true leaf): returns `1 + 0 + 0 = 1`.
  - If **only one** child exists (`l == 0` or `r == 0`): the missing side contributes `0`, so `1 + l + r` cleanly equals `1 + (the existing child's depth)`.
  - If **both** children exist (`l > 0 && r > 0`): returns `1 + min(l, r)`.
- **Data structures:** Only the recursion call stack (`O(h)` space).
- **Beginner intuition:** Never take the minimum against a missing child — a missing branch isn't a leaf, it's a dead end that doesn't exist. Only compare with `min(l, r)` when *both* left and right subtrees actually exist.

## F. Step-by-Step Dry Run

### Trace 1 — Example 1: `[3, 9, 20, null, null, 15, 7]`

| Node | `l` | `r` | Branch Taken | Returned Depth |
| --- | --- | --- | --- | --- |
| `9` | `0` | `0` | `l == 0 \|\| r == 0` -> `1 + 0 + 0` | `1` |
| `15` | `0` | `0` | `l == 0 \|\| r == 0` -> `1 + 0 + 0` | `1` |
| `7` | `0` | `0` | `l == 0 \|\| r == 0` -> `1 + 0 + 0` | `1` |
| `20` | `1` | `1` | `1 + min(1, 1)` | `2` |
| `3` | `1` | `2` | `1 + min(1, 2)` | **`2`** |

### Trace 2 — Example 2 (Skewed): `[2, null, 3, null, 4, null, 5, null, 6]`

| Node | `l` | `r` | Branch Taken | Returned Depth |
| --- | --- | --- | --- | --- |
| `6` | `0` | `0` | `1 + 0 + 0` | `1` |
| `5` | `0` | `1` | `l == 0` -> `1 + 0 + 1` | `2` |
| `4` | `0` | `2` | `l == 0` -> `1 + 0 + 2` | `3` |
| `3` | `0` | `3` | `l == 0` -> `1 + 0 + 3` | `4` |
| `2` | `0` | `4` | `l == 0` -> `1 + 0 + 4` | **`5`** |

## G. Visual Explanation

```mermaid
flowchart TD
    A["minDepth(node)"] --> B{"node == nullptr?"}
    B -- Yes --> C["Return 0"]
    B -- No --> D["l = minDepth(left), r = minDepth(right)"]
    D --> E{"l == 0 or r == 0?"}
    E -- Yes --> F["Return 1 + l + r (follow existing child or leaf)"]
    E -- No --> G["Return 1 + min(l, r) (both subtrees exist)"]
```

The `l == 0 || r == 0` check prevents the classic bug where a missing child (`0`) fools `min(l, r)` into thinking an internal single-child node is a leaf.

## H. C++ Solution

```cpp
/*
 * Problem: 111. Minimum Depth of Binary Tree
 * Difficulty: Easy
 * Primary Topic: Trees
 * Approach: Recursive DFS handling single-child nodes carefully
 * Time Complexity: O(n)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/minimum-depth-of-binary-tree/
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
    int minDepth(TreeNode* root) {
        int l=0;
        int r=0;

        if(root==nullptr) return 0;

        l=minDepth(root->left);
        r=minDepth(root->right);

        if(l==0 || r==0){
            return 1+l+r;
        }
        return 1+min(l,r);
    }
};
```

- `if (root == nullptr) return 0;` — base case for empty tree and missing children.
- `l = minDepth(root->left); r = minDepth(root->right);` — computes both subtree depths.
- `if (l == 0 || r == 0) return 1 + l + r;` — handles both leaves (`l = r = 0 -> 1`) and single-child nodes (`1 + non-zero child`).
- `return 1 + min(l, r);` — runs only when both subtrees are non-empty.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — DFS visits every node in the tree once.
- **Space Complexity:** `O(h)` — recursion stack depth equals tree height `h` (`O(log n)` balanced, `O(n)` worst-case skewed tree — up to `10^5` frames if fully skewed).

## J. Key Learnings

- **Main DSA concept:** Tree DFS edge-case handling (leaf vs. single-child internal node).
- **Key observation:** In `minDepth`, you cannot simply swap `max` for `min` in `maxDepth` — you must ignore empty (`0`) branches when the other child exists.
- **Common mistakes:**
  - Returning `1 + min(l, r)` directly, which returns `1` on Example 2 (`[2, null, 3, null, 4, null, 5, null, 6]`) instead of `5`.
  - Misinterpreting "nearest leaf" as "nearest `nullptr` pointer".
- **When to reuse this pattern:** Any root-to-leaf minimization problem (Minimum Path Sum on trees, Smallest String Starting From Leaf). Prefer BFS when trees may be deeply skewed with shallow leaves.
- **Similar problems:** [Maximum Depth of Binary Tree](https://leetcode.com/problems/maximum-depth-of-binary-tree/) (Easy), [Binary Tree Level Order Traversal](https://leetcode.com/problems/binary-tree-level-order-traversal/) (Medium).
