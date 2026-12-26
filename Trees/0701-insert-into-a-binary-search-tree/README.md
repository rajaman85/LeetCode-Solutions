# 701. Insert into a Binary Search Tree

## A. Problem Overview

- **Problem Number:** 701
- **Title:** Insert into a Binary Search Tree
- **Difficulty:** Medium
- **Topics & Patterns:** Tree, Binary Search Tree, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/insert-into-a-binary-search-tree/](https://leetcode.com/problems/insert-into-a-binary-search-tree/)
- **C++ Solution:** [0701-insert-into-a-binary-search-tree.cpp](./0701-insert-into-a-binary-search-tree.cpp)

## B. Understand the Problem

- **What is given?** The `root` of a valid BST (possibly empty) and a new integer `val` that is guaranteed **not** to exist in the tree.
- **What do we need to find?** Insert `val` into the BST so the resulting tree remains a valid BST.
- **Conditions:**
  - Every node in the left subtree remains `< node->val`, and every node in the right subtree remains `> node->val`.
  - Any valid resulting BST is accepted (inserting as a new leaf is the simplest and most standard way).
  - If `root` is `nullptr`, the new node becomes the root.
- **Expected output:** The `root` pointer of the updated BST.

## C. Examples

### Example 1

```
Input: root = [4,2,7,1,3], val = 5
Output: [4,2,7,1,3,5]
Explanation: Another accepted tree is:
```

- **Why:** `5 > 4` goes right to `7`; `5 < 7` goes left to `null`, so `5` is attached as `7`'s left child.

### Example 2

```
Input: root = [40,20,60,10,30,50,70], val = 25
Output: [40,20,60,10,30,50,70,null,null,25]
```

- **Why:** `25 < 40` -> left to `20`; `25 > 20` -> right to `30`; `25 < 30` -> left to `null`, so `25` becomes `30`'s left child.

### Example 3

```
Input: root = [4,2,7,1,3,null,null,null,null,null,null], val = 5
Output: [4,2,7,1,3,5]
```

- **Why:** Same BST structure and insertion path as Example 1.

### Constraints

- The number of nodes in the tree will be in the range `[0, 10^(4)]`.
- `-10^(8) <= Node.val <= 10^(8)`
- All the values `Node.val` are unique.
- `-10^(8) <= val <= 10^(8)`
- It's guaranteed that `val` does not exist in the original BST.

## D. Brute Force Approach

1. Perform an inorder traversal to obtain the sorted values, insert `val` at its sorted position.
2. Rebuild a brand-new BST from the entire array.

- **Time Complexity:** `O(n)` — touches every node in the tree.
- **Space Complexity:** `O(n)` — stores all values and creates a new tree.
- **Why optimization is needed:** You never need to move existing nodes to insert a new value in a BST — simply walk down one path and attach a new leaf at the first `NULL` slot!

## E. Optimized Approach

The submitted solution uses **recursive leaf insertion**.

- **Main observation:** Searching for a non-existent key `val` in a BST naturally terminates at the exact `NULL` child pointer where `val` belongs!
  - If `root == NULL`: allocate and return `new TreeNode(val)`.
  - If `val < root->val`: assign `root->left = insertIntoBST(root->left, val)`.
  - Otherwise (`val > root->val`): assign `root->right = insertIntoBST(root->right, val)`.
  - Return `root` unchanged to preserve all ancestor links.
- **Data structures:** Just the implicit recursion stack.
- **Why it works:** Every branch decision preserves BST ordering from root down to the new leaf, and returning the subtree root wires the new leaf cleanly into its parent (or makes it the new root if the tree was empty).
- **Alternatives & notes:**
  - An **iterative** version walking down with a `curr` pointer achieves `O(h)` time and **`O(1)` auxiliary space** (avoiding recursion stack usage).
  - Plain BST insertion does **not** self-balance, so inserting sorted values repeatedly creates a skewed tree (`h = n`).

## F. Step-by-Step Dry Run

Tracing **Example 2:** `root = [40, 20, 60, 10, 30, 50, 70]`, `val = 25`

| Step | Call | Comparison | Action | Return Value |
|------|------|------------|--------|--------------|
| 1 | `insertIntoBST(40, 25)` | `25 < 40` | `40->left = insertIntoBST(20, 25)` | waits on step 2 |
| 2 | `insertIntoBST(20, 25)` | `25 > 20` | `20->right = insertIntoBST(30, 25)` | waits on step 3 |
| 3 | `insertIntoBST(30, 25)` | `25 < 30` | `30->left = insertIntoBST(NULL, 25)` | waits on step 4 |
| 4 | `insertIntoBST(NULL, 25)` | `root == NULL` | Creates `new TreeNode(25)` | node `25` |
| 5 | Unwinding at `30` | — | Attaches `30->left = 25` | node `30` |
| 6 | Unwinding at `20`, `40` | — | Keeps `20->right = 30`, `40->left = 20` | node `40` |

Resulting tree level-order: `[40, 20, 60, 10, 30, 50, 70, null, null, 25]`.

## G. Visual Explanation

```mermaid
flowchart TD
    N40["40 (25 < 40, go left)"]
    N20["20 (25 > 20, go right)"]
    N60["60"]
    N10["10"]
    N30["30 (25 < 30, go left)"]
    N50["50"]
    N70["70"]
    N25["25 (NEW LEAF)"]

    N40 --> N20
    N40 --> N60
    N20 --> N10
    N20 --> N30
    N60 --> N50
    N60 --> N70
    N30 -.->|"attached here"| N25
```

Insertion follows the exact same path as searching for `25`, then replaces the `NULL` left pointer of node `30` with the new leaf `25`.

## H. C++ Solution

```cpp
/*
 * Problem: 701. Insert into a Binary Search Tree
 * Difficulty: Medium
 * Primary Topic: Trees
 * Approach: Recursive BST insertion preserving ordering property
 * Time Complexity: O(h)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/insert-into-a-binary-search-tree/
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
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        if (root == NULL) {
            return new TreeNode(val);
        }

        if (val < root->val) {
            root->left = insertIntoBST(root->left, val);
        }
        else {
            root->right = insertIntoBST(root->right, val);
        }

        return root;
    }
};
```

### Code Breakdown

- `if (root == NULL) return new TreeNode(val);` — Creates the new leaf at the empty spot (also handles inserting into an initially empty tree).
- `if (val < root->val) root->left = insertIntoBST(root->left, val);` — Routes smaller values left and stores the returned pointer.
- `else root->right = insertIntoBST(root->right, val);` — Routes larger values right and stores the returned pointer.
- `return root;` — Preserves all unchanged links back up to the root.

## I. Complexity Analysis

- **Time Complexity:** `O(h)` — Follows a single root-to-leaf path (`O(log n)` for a balanced BST, `O(n)` worst-case for a skewed BST).
- **Space Complexity:** `O(h)` — For the recursion call stack. (An iterative version achieves `O(1)` auxiliary space.)

## J. Key Learnings

- **Main DSA concept:** Recursive BST insertion using the "return updated subtree root" pattern.
- **Key observation:** Any unique new value always has a valid home as a **leaf** at the exact `NULL` pointer where search fails.
- **Common mistakes:**
  - Not assigning the return value (`insertIntoBST(root->left, val);` without `root->left = ...`), so the new node is lost and leaked.
  - Forgetting to return `root` at the end of the function.
  - Forgetting the empty-tree case (`root == NULL`), which the base case handles automatically.
- **When to reuse this pattern:** Almost every recursive BST modification (insertion, deletion, trimming a BST, pruning).
- **Similar problems:**
  - [Search in a Binary Search Tree](https://leetcode.com/problems/search-in-a-binary-search-tree/) (Easy)
  - [Delete Node in a BST](https://leetcode.com/problems/delete-node-in-a-bst/) (Medium)
