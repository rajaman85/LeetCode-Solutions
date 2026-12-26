# 99. Recover Binary Search Tree

## A. Problem Overview

- **Problem #:** 99
- **Title:** Recover Binary Search Tree
- **Difficulty:** Medium
- **Topics & Patterns:** Tree, Depth-First Search, Binary Search Tree, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/recover-binary-search-tree/](https://leetcode.com/problems/recover-binary-search-tree/)
- **C++ Solution:** [0099-recover-binary-search-tree.cpp](./0099-recover-binary-search-tree.cpp)

## B. Understand the Problem

- **What is given?** The `root` of a Binary Search Tree (BST) where the values of **exactly two** nodes were swapped by mistake.
- **What to find?** Restore the BST to its valid state **in place** by swapping those two node values back.
- **Conditions:**
  - Do **not** alter the tree's pointer structure (`left`/`right` links stay the same).
  - Only the values of the two mistakenly swapped nodes should be exchanged.
- **Expected output?** `void` (modifies the tree rooted at `root` in place).

## C. Examples

### Example 1

```text
Input: root = [1,3,null,null,2]
Output: [3,1,null,null,2]
Explanation: 3 cannot be a left child of 1 because 3 > 1. Swapping 1 and 3 makes the BST valid.
```

Inorder traversal gives `[3, 2, 1]` instead of `[1, 2, 3]`. Two drops appear (`3 > 2` and `2 > 1`), identifying `first = 3` and `second = 1`. Swapping their values restores `[1, 2, 3]`.

### Example 2

```text
Input: root = [3,1,4,null,null,2]
Output: [2,1,4,null,null,3]
Explanation: 2 cannot be in the right subtree of 3 because 2 < 3. Swapping 2 and 3 makes the BST valid.
```

Inorder traversal gives `[1, 3, 2, 4]` instead of `[1, 2, 3, 4]`. One drop appears (`3 > 2`), identifying `first = 3` and `second = 2`. Swapping restores `[1, 2, 3, 4]`.

### Constraints

- The number of nodes in the tree is in the range `[2, 1000]`.
- `-2^(31) <= Node.val <= 2^(31) - 1`

### Follow up

A solution using `O(n)` space is pretty straight-forward. Could you devise a constant `O(1)` space solution?

## D. Brute Force Approach

1. Perform an inorder traversal collecting both node pointers and their values into two arrays.
2. Sort the values array in ascending order (`O(n log n)`).
3. Write the sorted values back into the node pointers in inorder sequence.

- **Time Complexity:** `O(n log n)`.
- **Space Complexity:** `O(n)` for storing the node pointers and sorted values.
- **Why optimize?** We don't need to sort the entire array or store all nodes — only *two* nodes are out of place!

## E. Optimized Approach

The submitted solution finds the two misplaced nodes directly during a single **inorder DFS traversal**:

- **Main observation:** The inorder traversal of a valid BST is strictly sorted ascending. Swapping exactly two values in a sorted array creates **either 1 or 2 inversions** (`prev->val > root->val`):
  - **Case 1 — Adjacent swap** (e.g., `[1, 3, 2, 4]`): Exactly **1 inversion** (`3 > 2`). The two swapped nodes are `first = prev (3)` and `second = root (2)`.
  - **Case 2 — Non-adjacent swap** (e.g., `[1, 6, 3, 4, 5, 2, 7]`): Exactly **2 inversions**:
    - First inversion (`6 > 3`): set `first = prev (6)` and `second = root (3)`.
    - Second inversion (`5 > 2`): keep `first` unchanged (`6`) and update `second = root (2)`.
  - Notice that the exact same rule handles *both* cases seamlessly:
    ```cpp
    if (!first) first = prev;
    second = root;
    ```
- **Data structures:** Three pointers (`prev`, `first`, `second`) plus the recursion call stack (`O(h)` space).
- **Follow-up note (`O(1)` space):** To strictly satisfy the `O(1)` space follow-up even on skewed trees, replace recursion with **Morris Inorder Traversal**, keeping the exact same `prev / first / second` comparison logic.
- **Beginner intuition:** Read the sorted sequence from left to right. The *first* time a number is smaller than the previous one, the previous number was bumped forward too early (`first = prev`). Keep scanning, and always record the later smaller number (`second = root`) in case a second drop shows up.

## F. Step-by-Step Dry Run

Trace with **Example 2:** `root = [3, 1, 4, null, null, 2]` (inorder order of values: `1, 3, 2, 4`).

| Visit # | `prev` | `root` | `prev->val > root->val`? | `first` | `second` | New `prev` |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | `null` | `1` | no (`prev` is null) | `null` | `null` | `1` |
| 2 | `1` | `3` | `1 > 3`? no | `null` | `null` | `3` |
| 3 | `3` | `2` | **`3 > 2`? YES!** | `3` (`!first`) | `2` | `2` |
| 4 | `2` | `4` | `2 > 4`? no | `3` | `2` | `4` |

After traversal: `swap(first->val, second->val)` swaps **`3`** and **`2`**.
Inorder becomes `[1, 2, 3, 4]` and the tree becomes **`[2, 1, 4, null, null, 3]`**.

*(Non-adjacent check, Example 1 `[1, 3, null, null, 2]`, inorder `3, 2, 1`: Visit `3` -> `prev=3`; Visit `2` -> `3 > 2` sets `first=3, second=2`; Visit `1` -> `2 > 1` keeps `first=3`, updates `second=1`. Swaps `3` and `1`!)*

## G. Visual Explanation

```mermaid
flowchart TD
    A["Inorder DFS: visit node"] --> B{"prev exists and prev.val > node.val?"}
    B -- No --> E["prev = node"]
    B -- Yes --> C{"first == nullptr?"}
    C -- Yes --> D["first = prev"]
    C -- No --> F["second = node"]
    D --> F
    F --> E
    E --> G["Continue to right subtree"]
    G --> H["After DFS: swap(first.val, second.val)"]
```

Whether the swapped pair produces one drop or two drops in the inorder sequence, updating `first` only on the first drop and `second` on every drop always isolates the exact pair to swap.

## H. C++ Solution

```cpp
/*
 * Problem: 99. Recover Binary Search Tree
 * Difficulty: Medium
 * Primary Topic: Trees
 * Approach: Inorder DFS tracking two swapped nodes via prev pointer
 * Time Complexity: O(n)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/recover-binary-search-tree/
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
    TreeNode* first=nullptr;
    TreeNode* second=nullptr;
    TreeNode* prev= nullptr;

    void inorder(TreeNode* root){
        if (!root) return;

        inorder(root->left);

        if (prev && prev->val > root->val) {
            if (!first)
                first = prev;
            second = root;
        }
        prev = root;
        inorder(root->right);
    }

    void recoverTree(TreeNode* root) {
        inorder(root);
        swap(first->val, second->val);

    }
};
```

- `first`, `second`, `prev` — track the first misplaced node, second misplaced node, and previously visited inorder node across recursive calls.
- `if (prev && prev->val > root->val)` — detects every inversion where the BST's sorted inorder property is violated.
- `if (!first) first = prev; second = root;` — handles both adjacent (1 inversion) and non-adjacent (2 inversions) swaps cleanly.
- `swap(first->val, second->val);` — restores the BST without changing any tree pointers.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — performs a single inorder traversal visiting every node once.
- **Space Complexity:** `O(h)` — recursion stack depth equals tree height `h` (`O(log n)` for balanced BSTs, `O(n)` for a skewed tree). *(Use Morris traversal to achieve `O(1)` extra space.)*

## J. Key Learnings

- **Main DSA concept:** BST sorted inorder invariant & inversion detection.
- **Key observation:** Swapping two elements of a sorted sequence causes either 1 inversion (adjacent) or 2 inversions (non-adjacent); `first` comes from `prev` of the first inversion, and `second` comes from `curr` of the last inversion.
- **Common mistakes / caveats:**
  - Setting `second = root` inside an `else` branch — breaks when the two swapped nodes are *adjacent* (only 1 inversion occurs, so `second` would stay `nullptr`!).
  - **Reusing the `Solution` object caveat:** In the submitted code, `first`, `second`, and `prev` are class members that are *not* reset at the start of `recoverTree()`. Calling `recoverTree()` twice on the same `Solution` instance would retain stale pointers. Resetting them to `nullptr` inside `recoverTree()` (or passing by reference) avoids that bug.
  - Using `Node.val` comparison with a sentinel `INT_MIN` instead of a `TreeNode* prev` pointer fails when a node literally holds `INT_MIN`! Using `TreeNode* prev = nullptr` avoids that trap completely.
- **When to reuse this pattern:** Finding misplaced/corrupted elements in a BST or nearly sorted array.
- **Similar problems:** Validate Binary Search Tree (LeetCode 98), Binary Tree Inorder Traversal (LeetCode 94), Kth Smallest Element in a BST (LeetCode 230).
