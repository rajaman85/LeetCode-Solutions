# 230. Kth Smallest Element in a BST

## A. Problem Overview

- **Problem Number:** 230
- **Title:** Kth Smallest Element in a BST
- **Difficulty:** Medium
- **Topics & Patterns:** Tree, Depth-First Search, Binary Search Tree, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/kth-smallest-element-in-a-bst/](https://leetcode.com/problems/kth-smallest-element-in-a-bst/)
- **C++ Solution:** [0230-kth-smallest-element-in-a-bst.cpp](./0230-kth-smallest-element-in-a-bst.cpp)

## B. Understand the Problem

- **What is given?** The `root` of a Binary Search Tree (BST) with `n` nodes, and a 1-indexed integer `k`.
- **What do we need to find?** The `k`-th smallest value among all node values in the BST.
- **Conditions:**
  - In a BST, every node in the left subtree is smaller than the root, and every node in the right subtree is larger than the root.
  - `1 <= k <= n`, so the `k`-th smallest element is guaranteed to exist.
- **Expected output:** The integer value of the `k`-th smallest node.

## C. Examples

### Example 1

```
Input: root = [3,1,4,null,2], k = 1
Output: 1
```

- **Why:** Sorted values in the BST are `[1, 2, 3, 4]`. The 1st smallest value is `1`.

### Example 2

```
Input: root = [5,3,6,2,4,null,null,1], k = 3
Output: 3
```

- **Why:** Sorted values in the BST are `[1, 2, 3, 4, 5, 6]`. The 3rd smallest value is `3`.

### Constraints

- The number of nodes in the tree is `n`.
- `1 <= k <= n <= 10^(4)`
- `0 <= Node.val <= 10^(4)`
- **Follow up:** If the BST is modified often (i.e., we can do insert and delete operations) and you need to find the kth smallest frequently, how would you optimize?

## D. Brute Force Approach

1. Run any traversal (DFS or BFS) to collect all `n` node values into a vector.
2. Sort the vector with `std::sort`.
3. Return `values[k - 1]`.

- **Time Complexity:** `O(n log n)` — ignores the BST ordering property.
- **Space Complexity:** `O(n)` — stores all node values.
- **Why optimization is needed:** A BST is *already* sorted when traversed in inorder! We don't need to sort or store every value in an array.

## E. Optimized Approach

The submitted solution uses **inorder DFS** with a running counter `count` and answer variable `ans`.

- **Main observation:** An **inorder traversal (`Left -> Root -> Right`)** of any valid BST visits all node values in **strictly ascending sorted order**. So the `k`-th node visited in inorder is the `k`-th smallest element.
- **Data structures:** Only the implicit recursion call stack and two integer member variables (`count` and `ans`).
- **Why it works:** Incrementing `count` when processing each node tracks its 1-based sorted rank. When `count == k`, we capture `ans = root->val`.
- **Important caveats in the submitted code:**
  1. **Missing early-exit guard across ancestor calls:** When `count == k`, the code sets `ans = root->val; return;`, skipping only that node's *own* right subtree. When control returns to parent frames, they do **not** check `if (count >= k) return;` — so parents continue incrementing `count` and recursing into their right subtrees! The answer is still **100% correct** (since `count` only equals `k` once), but the actual worst-case time complexity is **`O(n)`**, not strictly `O(h + k)` as written in the file header comment. Adding `if (!root || count >= k) return;` at the top fixes it to true `O(h + k)`.
  2. **Member state reuse:** `count` and `ans` are not reset inside `kthSmallest`, so calling it twice on the same `Solution` instance would carry over stale state.
- **Follow-up optimization (frequent inserts/deletes):** Augment each BST node with a `leftSize` (or `subtreeSize`) count, updated during inserts/deletes. Then `kthSmallest` becomes a binary-search-like walk down the tree in `O(h)` time (`O(log n)` if balanced like an AVL or Red-Black tree).

## F. Step-by-Step Dry Run

Tracing **Example 2:** `root = [5, 3, 6, 2, 4, null, null, 1]`, `k = 3`

Exact execution of the submitted code (notice steps 4–5 after `ans` is found!):

| Step | Node Processed (Inorder) | `count` Before | `count` After | `count == k`? | `ans` | Notes |
|------|--------------------------|----------------|---------------|---------------|-------|-------|
| 1 | `1` | `0` | `1` | No | `0` | Deepest left node visited first |
| 2 | `2` | `1` | `2` | No | `0` | Right child of `2` is null |
| 3 | `3` | `2` | `3` | **Yes** | **`3`** | Saves `ans = 3` and returns (skips `4`) |
| 4 | `5` | `3` | `4` | No | `3` | Ancestor resumes — no `count >= k` guard |
| 5 | `6` | `4` | `5` | No | `3` | Right subtree of `5` still visited |

Final return value: `ans = 3`.

## G. Visual Explanation

```mermaid
flowchart TD
    N5["5 (visit 4th, count = 4)"]
    N3["3 (visit 3rd, count = 3 -> ans = 3)"]
    N6["6 (visit 5th, count = 5)"]
    N2["2 (visit 2nd, count = 2)"]
    N4["4 (skipped by return at 3)"]
    N1["1 (visit 1st, count = 1)"]

    N5 --> N3
    N5 --> N6
    N3 --> N2
    N3 -.->|"skipped"| N4
    N2 --> N1
```

Inorder visits `1 -> 2 -> 3`, recording `ans = 3` at `count == 3` and skipping `3`'s right child `4`. Without an entry guard `if (count >= k) return;`, the ancestor `5` and its right child `6` are still visited afterward, though `ans` stays `3`.

## H. C++ Solution

```cpp
/*
 * Problem: 230. Kth Smallest Element in a BST
 * Difficulty: Medium
 * Primary Topic: Trees
 * Approach: Inorder DFS stopping at the kth visited node
 * Time Complexity: O(h + k)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/kth-smallest-element-in-a-bst/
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
    int count = 0;
    int ans = 0;

    void inorder(TreeNode* root, int k) {
        if (root == NULL) return;

        inorder(root->left, k);

        count++;

        if (count == k) {
            ans = root->val;
            return;
        }

        inorder(root->right, k);
    }

    int kthSmallest(TreeNode* root, int k) {
        inorder(root, k);
        return ans;
    }
};
```

### Code Breakdown

- `int count = 0; int ans = 0;` — Tracks how many nodes have been visited in inorder and stores the target value.
- `if (root == NULL) return;` — Base case for missing subtrees.
- `inorder(root->left, k);` — Always visit smaller elements first.
- `count++; if (count == k) { ans = root->val; return; }` — Record the `k`-th visited node and skip its right subtree.
- `inorder(root->right, k);` — Otherwise continue to larger elements.
- `kthSmallest` runs `inorder(root, k)` and returns `ans`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` worst-case in the **actual submitted code** because after `count == k` returns, parent calls still resume, increment `count`, and traverse their right subtrees. (Adding `if (count >= k) return;` at the start of `inorder` — or using an iterative stack with a loop exit — gives the textbook `O(h + k)` time claimed in the file comment.)
- **Space Complexity:** `O(h)` — For the recursion call stack, where `h` is the tree height (`O(log n)` balanced, `O(n)` skewed).

## J. Key Learnings

- **Main DSA concept:** Inorder traversal of a BST yields values in sorted order.
- **Key observation:** You don't need to store the sorted array — counting visits on the fly uses `O(h)` space instead of `O(n)`.
- **Common mistakes:**
  - Treating `k` as 0-indexed instead of 1-indexed.
  - Thinking `return;` inside a recursive call stops the *entire* recursion rather than just the current stack frame!
  - Reusing class members `count` / `ans` without resetting them across calls.
- **When to reuse this pattern:** Any BST order-statistics problem (k-th smallest, k-th largest via reverse inorder `Right -> Root -> Left`, BST validation, closest values).
- **Similar problems:**
  - [Binary Tree Inorder Traversal](https://leetcode.com/problems/binary-tree-inorder-traversal/) (Easy)
  - [Second Minimum Node In a Binary Tree](https://leetcode.com/problems/second-minimum-node-in-a-binary-tree/) (Easy)
  - [Validate Binary Search Tree](https://leetcode.com/problems/validate-binary-search-tree/) (Medium)
