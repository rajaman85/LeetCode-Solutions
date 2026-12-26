# 1382. Balance a Binary Search Tree

## A. Problem Overview

- **Problem Number:** 1382
- **Title:** Balance a Binary Search Tree
- **Difficulty:** Medium
- **Topics & Patterns:** Divide and Conquer, Greedy, Tree, Depth-First Search, Binary Search Tree, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/balance-a-binary-search-tree/](https://leetcode.com/problems/balance-a-binary-search-tree/)
- **C++ Solution:** [1382-balance-a-binary-search-tree.cpp](./1382-balance-a-binary-search-tree.cpp)

## B. Understand the Problem

- **What is given?** The `root` of a Binary Search Tree (BST) that may be unbalanced (even completely skewed like a linked list).
- **What do we need to find?** A **height-balanced** BST containing the exact same node values.
- **Conditions:**
  - A binary tree is height-balanced if for **every** node, the depth of its left and right subtrees differs by at most `1`.
  - The BST property must still hold.
  - If multiple balanced BSTs exist, return any of them.
- **Expected output:** The `root` pointer of a balanced BST with the same values.

## C. Examples

### Example 1

```
Input: root = [1,null,2,null,3,null,4,null,null]
Output: [2,1,3,null,null,null,4]
Explanation: This is not the only correct answer, [3,1,4,null,2] is also correct.
```

- **Why:** The input is a right-skewed chain `1 -> 2 -> 3 -> 4`. Rebuilding around the middle element produces root `2`, left child `1`, right child `3`, and `3`'s right child `4` — every node's subtree heights differ by at most `1`.

### Example 2

```
Input: root = [2,1,3]
Output: [2,1,3]
```

- **Why:** The input is already balanced.

### Constraints

- The number of nodes in the tree is in the range `[1, 10^(4)]`.
- `1 <= Node.val <= 10^(5)`

## D. Brute Force Approach

Repeatedly find unbalanced nodes and perform ad-hoc AVL/tree rotations — or collect values, sort them in `O(n log n)`, and build a balanced tree.

- Sorting ignores the fact that the input is **already a BST**, wasting an extra `log n` factor (`O(n log n)` instead of `O(n)`).
- Reusing inorder traversal skips sorting completely and keeps the logic much simpler and faster.

## E. Optimized Approach

The submitted solution uses **Inorder Traversal + Divide-and-Conquer Reconstruction** (the exact same idea as *Convert Sorted Array to Binary Search Tree*, LeetCode 108).

- **Main observation:**
  1. An **inorder traversal** of any BST outputs its values in **sorted order** in `O(n)` time — no sorting needed!
  2. Given a sorted array `arr[left..right]`, picking the **middle element** `mid = left + (right - left) / 2` as the root splits the remaining elements into two halves whose sizes differ by at most `1`.
  3. Recursively building the left subtree from `[left, mid - 1]` and the right subtree from `[mid + 1, right]` guarantees a height-balanced BST.
- **Data structures:** `vector<int> arr` to store the sorted values, plus the recursion call stack.
- **Why it works:** Because each recursive call divides the subarray size roughly in half, the left and right subtrees of every node always have heights differing by at most `1`, and total height is `floor(log2(n)) + 1`.
- **Caveats / Alternatives in submitted code:**
  - `arr` is a class member vector that is **not cleared** inside `balanceBST`. Fine for LeetCode (fresh `Solution` object per test), but calling `arr.clear()` first avoids stale data if reused.
  - The code allocates brand-new `TreeNode` objects instead of reusing existing nodes. An **in-place** alternative is the **Day–Stout–Warren (DSW)** algorithm, which achieves `O(n)` time and `O(1)` extra space by flattening into a vine and performing rotations, though it is significantly harder to implement.

## F. Step-by-Step Dry Run

Tracing **Example 1:** `root = [1, null, 2, null, 3, null, 4]`

**Phase 1 — Inorder Traversal:**
Visits `1 -> 2 -> 3 -> 4`, producing `arr = [1, 2, 3, 4]` (indices `0..3`).

**Phase 2 — Divide-and-Conquer `build(left, right)`:**

| Step | Call | `mid = left + (right - left) / 2` | Created Node `arr[mid]` | Left Subcall | Right Subcall |
|------|------|-----------------------------------|-------------------------|--------------|---------------|
| 1 | `build(0, 3)` | `1` | `2` | `build(0, 0)` | `build(2, 3)` |
| 2 | `build(0, 0)` | `0` | `1` | `build(0, -1)` -> `NULL` | `build(1, 0)` -> `NULL` |
| 3 | `build(2, 3)` | `2` | `3` | `build(2, 1)` -> `NULL` | `build(3, 3)` |
| 4 | `build(3, 3)` | `3` | `4` | `build(3, 2)` -> `NULL` | `build(4, 3)` -> `NULL` |

Resulting balanced tree: root `2`, left `1`, right `3`, and `3`'s right `4` -> level-order `[2, 1, 3, null, null, null, 4]`.

## G. Visual Explanation

```mermaid
flowchart LR
    subgraph Skewed["1. Skewed Input BST"]
        S1["1"] --> S2["2"] --> S3["3"] --> S4["4"]
    end

    subgraph Sorted["2. Inorder Array"]
        ARR["arr = [1, 2, 3, 4]"]
    end

    subgraph Balanced["3. Rebuilt Balanced BST"]
        B2["2 (mid = 1)"]
        B1["1 (mid = 0)"]
        B3["3 (mid = 2)"]
        B4["4 (mid = 3)"]
        B2 --> B1
        B2 --> B3
        B3 --> B4
    end

    Skewed -->|"inorder()"| Sorted -->|"build(0, 3)"| Balanced
```

Flattening the skewed BST via inorder traversal turns the balancing problem into splitting a sorted array at its midpoint recursively.

## H. C++ Solution

```cpp
/*
 * Problem: 1382. Balance a Binary Search Tree
 * Difficulty: Medium
 * Primary Topic: Trees
 * Approach: Inorder traversal to sorted array, then rebuild balanced BST
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/balance-a-binary-search-tree/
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
    vector<int> arr;

    void inorder(TreeNode* root) {
        if (root == NULL) return;

        inorder(root->left);
        arr.push_back(root->val);
        inorder(root->right);
    }

    TreeNode* build(int left, int right) {
        if (left > right) return NULL;

        int mid = left + (right - left) / 2;

        TreeNode* root = new TreeNode(arr[mid]);

        root->left = build(left, mid - 1);
        root->right = build(mid + 1, right);

        return root;
    }

    TreeNode* balanceBST(TreeNode* root) {
        inorder(root);
        return build(0, arr.size() - 1);
    }
};
```

### Code Breakdown

- `vector<int> arr;` — Holds the sorted values produced by inorder traversal.
- `inorder(TreeNode* root)` — Collects all BST values in ascending order in `O(n)` time.
- `if (left > right) return NULL;` — Base case for an empty index range.
- `int mid = left + (right - left) / 2;` — Overflow-safe midpoint selection.
- `TreeNode* root = new TreeNode(arr[mid]);` — Picks the midpoint as the subtree root to keep both halves balanced.
- `root->left = build(left, mid - 1); root->right = build(mid + 1, right);` — Recursively builds left and right halves.
- `balanceBST` runs `inorder(root)` and returns `build(0, arr.size() - 1)`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — `inorder()` visits each of the `n` nodes once, and `build()` creates each of the `n` nodes once with `O(1)` work per node.
- **Space Complexity:** `O(n)` — `arr` stores all `n` values (and `n` new `TreeNode`s are allocated; recursion stack is `O(n)` during `inorder` on a skewed input and `O(log n)` during `build`).

## J. Key Learnings

- **Main DSA concept:** Combining two classic primitives — **BST Inorder = Sorted Array** and **Sorted Array -> Balanced BST (Divide & Conquer)**.
- **Key observation:** You don't need tricky AVL rotations when full reconstruction is allowed; choosing the midpoint guarantees balance globally in `O(n)`.
- **Common mistakes:**
  - Using `left >= right` instead of `left > right` (drops single-element leaf nodes!).
  - Passing `mid` instead of `mid - 1` / `mid + 1` (causes infinite recursion).
  - Forgetting to clear class member `arr` if reusing the `Solution` object.
- **When to reuse this pattern:** Whenever you need to convert any BST or sorted sequence into a minimum-height balanced BST.
- **Similar problems:**
  - [Convert Sorted Array to Binary Search Tree](https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/) (Easy)
  - [Convert Sorted List to Binary Search Tree](https://leetcode.com/problems/convert-sorted-list-to-binary-search-tree/) (Medium)
