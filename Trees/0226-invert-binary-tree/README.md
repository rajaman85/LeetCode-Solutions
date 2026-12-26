# 226. Invert Binary Tree

## A. Problem Overview

- **Problem Number:** 226
- **Title:** Invert Binary Tree
- **Difficulty:** Easy
- **Topics & Patterns:** Tree, Depth-First Search, Breadth-First Search, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/invert-binary-tree/](https://leetcode.com/problems/invert-binary-tree/)
- **C++ Solution:** [0226-invert-binary-tree.cpp](./0226-invert-binary-tree.cpp)
- **Interactive Visualization:** [visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** The `root` of a binary tree.
- **What do we need to find?** The mirror image of the entire binary tree — every node's left and right children must be swapped.
- **Conditions:**
  - The inversion happens recursively at **every** node, not just at the root.
  - An empty tree (`nullptr`) remains empty.
  - Modifying the tree in place is allowed and standard.
- **Expected output:** The `root` pointer of the inverted tree.

## C. Examples

### Example 1

```
Input: root = [4,2,7,1,3,6,9]
Output: [4,7,2,9,6,3,1]
```

- **Why:**
  - At `4`, children `2` and `7` swap -> left is `7`, right is `2`.
  - At `7`, children `6` and `9` swap -> left is `9`, right is `6`.
  - At `2`, children `1` and `3` swap -> left is `3`, right is `1`.

### Example 2

```
Input: root = [2,1,3]
Output: [2,3,1]
```

- **Why:** Root `2` swaps its left child `1` and right child `3`.

### Example 3

```
Input: root = []
Output: []
```

- **Why:** There are no nodes to swap, so return `nullptr`.

### Constraints

- The number of nodes in the tree is in the range `[0, 100]`.
- `-100 <= Node.val <= 100`

## D. Brute Force Approach

Every node's two child pointers must be inspected and swapped at least once to mirror the whole tree, so there is no slower brute-force version. The alternative of allocating an entirely new mirrored tree still runs in `O(n)` time but wastes `O(n)` extra heap memory for new nodes instead of swapping pointers in place.

## E. Optimized Approach

The submitted solution uses **in-place recursive DFS (preorder swap)**.

- **Main observation:** Mirroring a tree rooted at `root` is equivalent to:
  1. Swap `root->left` and `root->right`.
  2. Mirror the (new) left subtree.
  3. Mirror the (new) right subtree.
- **Data structures:** Just a temporary `TreeNode* temp` pointer per swap and the implicit recursion stack.
- **Why it works:** Because every node has its `left` and `right` pointers swapped once, the left-right ordering reverses at every depth of the tree.
- **Order flexibility:** Swapping *before* recursing (preorder) and swapping *after* recursing (postorder) both work identically. Swapping *between* the two calls (inorder) would require care because the original left child moves to the right slot — you'd have to recurse on `root->left` twice!
- **Iterative alternative:** A BFS `queue<TreeNode*>` (or DFS `stack<TreeNode*>`) avoids recursion stack overflow on very deep trees, with `O(w)` queue space (where `w` is maximum width) or `O(h)` stack space.

## F. Step-by-Step Dry Run

Tracing **Example 1:** `root = [4, 2, 7, 1, 3, 6, 9]`

| Step | Node Visited | Before Swap `(left, right)` | After Swap `(left, right)` | Next Calls |
|------|--------------|-----------------------------|----------------------------|------------|
| 1 | `4` | `(2, 7)` | `(7, 2)` | `invertTree(7)`, then `invertTree(2)` |
| 2 | `7` | `(6, 9)` | `(9, 6)` | `invertTree(9)`, then `invertTree(6)` |
| 3 | `9` | `(null, null)` | `(null, null)` | `null`, `null` -> returns `9` |
| 4 | `6` | `(null, null)` | `(null, null)` | `null`, `null` -> returns `6` |
| 5 | `2` | `(1, 3)` | `(3, 1)` | `invertTree(3)`, then `invertTree(1)` |
| 6 | `3` | `(null, null)` | `(null, null)` | `null`, `null` -> returns `3` |
| 7 | `1` | `(null, null)` | `(null, null)` | `null`, `null` -> returns `1` |

Result level-order traversal: `[4, 7, 2, 9, 6, 3, 1]`.

## G. Visual Explanation

```mermaid
flowchart LR
    subgraph Before["Before Inversion"]
        B4["4"] --> B2["2"]
        B4 --> B7["7"]
        B2 --> B1["1"]
        B2 --> B3["3"]
        B7 --> B6["6"]
        B7 --> B9["9"]
    end

    subgraph After["After Inversion"]
        A4["4"] --> A7["7"]
        A4 --> A2["2"]
        A7 --> A9["9"]
        A7 --> A6["6"]
        A2 --> A3["3"]
        A2 --> A1["1"]
    end

    Before -->|"Swap left and right at every node"| After
```

Every internal node swaps its two child pointers in place, flipping the entire tree horizontally while keeping the root `4` in place.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 226. Invert Binary Tree
 * Difficulty: Easy
 * Primary Topic: Trees
 * Approach: Recursive DFS swapping left and right children
 * Time Complexity: O(n)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/invert-binary-tree/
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
    TreeNode* invertTree(TreeNode* root) {
        if(root==nullptr) return nullptr;

        TreeNode* temp= root->left;
        root->left= root->right;
        root->right= temp;

        invertTree(root->left);
        invertTree(root->right);

        return root;
    }
};
```

### Code Breakdown

- `if (root == nullptr) return nullptr;` — Base case: nothing to invert for a null subtree.
- `TreeNode* temp = root->left; root->left = root->right; root->right = temp;` — Standard three-line pointer swap (equivalent to `swap(root->left, root->right)`).
- `invertTree(root->left); invertTree(root->right);` — Recursively invert both child subtrees (now sitting in their swapped positions).
- `return root;` — Return the same root pointer, now heading the inverted tree.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — Every node is visited once, performing an `O(1)` pointer swap.
- **Space Complexity:** `O(h)` — Used by the recursion call stack, where `h` is the tree height (`O(log n)` for a balanced tree, `O(n)` for a skewed tree). No new tree nodes are allocated.

## J. Key Learnings

- **Main DSA concept:** In-place tree mutation with recursive DFS (trusting recursion to handle both subtrees).
- **Key observation:** Swapping before recursing works because after the swap, both children still need to be inverted once — it doesn't matter which order we visit them in.
- **Common mistakes:**
  - Overwriting `root->left = root->right` without saving the original `root->left` in `temp`.
  - Forgetting the `root == nullptr` base case.
  - Accidentally swapping *between* `invertTree(root->left)` and `invertTree(root->right)`, which inverts one subtree twice and leaves the other untouched!
- **When to reuse this pattern:** Mirroring, flipping, or transforming every node of a binary tree symmetrically (e.g., checking symmetric trees, flipping equivalent trees).
- **Similar problems:**
  - [Reverse Odd Levels of Binary Tree](https://leetcode.com/problems/reverse-odd-levels-of-binary-tree/) (Medium)
  - [Symmetric Tree](https://leetcode.com/problems/symmetric-tree/) (Easy)
  - [Flip Equivalent Binary Trees](https://leetcode.com/problems/flip-equivalent-binary-trees/) (Medium)
