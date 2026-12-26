# 450. Delete Node in a BST

## A. Problem Overview

- **Problem Number:** 450
- **Title:** Delete Node in a BST
- **Difficulty:** Medium
- **Topics & Patterns:** Tree, Binary Search Tree, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/delete-node-in-a-bst/](https://leetcode.com/problems/delete-node-in-a-bst/)
- **C++ Solution:** [0450-delete-node-in-a-bst.cpp](./0450-delete-node-in-a-bst.cpp)
- **Interactive Visualization:** [visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** The `root` of a valid Binary Search Tree (all values unique) and an integer `key`.
- **What do we need to find?** The updated BST after removing the node whose value equals `key` (if it exists).
- **Conditions:**
  - Stage 1: Search for `key` using the BST ordering property.
  - Stage 2: If found, remove it while keeping the **BST property** intact (left subtree < node < right subtree).
  - If `key` is not in the tree, leave the tree unchanged.
  - Multiple valid BSTs may result (replacing with inorder successor or inorder predecessor are both valid).
- **Expected output:** The `root` pointer (possibly updated if the original root was deleted) of the resulting BST.

## C. Examples

### Example 1

```
Input: root = [5,3,6,2,4,null,7], key = 3
Output: [5,4,6,2,null,null,7]
Explanation: Given key to delete is 3. So we find the node with value 3 and delete it.
One valid answer is [5,4,6,2,null,null,7], shown in the above BST.
Please notice that another valid answer is [5,2,6,null,4,null,7] and it's also accepted.
```

- **Why:** Node `3` has two children (`2` and `4`). Its **inorder successor** (smallest node in its right subtree) is `4`. Replacing `3` with `4` and deleting the original `4` preserves valid BST order.

### Example 2

```
Input: root = [5,3,6,2,4,null,7], key = 0
Output: [5,3,6,2,4,null,7]
Explanation: The tree does not contain a node with value = 0.
```

- **Why:** Searching for `0` reaches `null`, so nothing is deleted.

### Example 3

```
Input: root = [], key = 0
Output: []
```

- **Why:** An empty tree stays empty.

### Constraints

- The number of nodes in the tree is in the range `[0, 10^(4)]`.
- `-10^(5) <= Node.val <= 10^(5)`
- Each node has a unique value.
- `root` is a valid binary search tree.
- `-10^(5) <= key <= 10^(5)`
- **Follow up:** Could you solve it with time complexity O(height of tree)?

## D. Brute Force Approach

1. Collect all node values via traversal into an array, skipping `key`.
2. Rebuild a brand-new BST from the remaining values.

- **Time Complexity:** `O(n)` to collect and rebuild the entire tree.
- **Space Complexity:** `O(n)` for the array and newly allocated nodes.
- **Why optimization is needed:** We only need to change one path in the BST, not touch all `n` nodes. Exploiting BST ordering solves it in `O(h)` time.

## E. Optimized Approach

The submitted solution uses **recursive BST deletion with the inorder successor**.

- **Main observation:** When we locate `root->val == key`, there are **3 structural cases**:
  1. **Leaf (no children):** Both `left` and `right` are `NULL` -> return `NULL` (handled by `if (root->left == NULL) return root->right;`).
  2. **One child:** Return the single non-null child to reconnect it directly to the parent.
  3. **Two children:** We cannot simply remove the node without leaving two orphaned subtrees. Instead, find its **inorder successor** (the leftmost node in `root->right` — the smallest value strictly greater than `root->val`), copy that value into `root->val`, and recursively delete that successor from `root->right`.
- **Why it works:** The inorder successor is guaranteed to be larger than everything in `root->left` and smaller than everything else in `root->right`, so BST ordering remains valid. Even better, the successor has **no left child**, so deleting it hits Case 1 or Case 2 immediately!
- **Data structures:** Just pointers and the recursion call stack.
- **Caveats / Alternatives:**
  - The submitted code does **not** call `delete` on the unlinked node (standard and harmless on LeetCode, though in production C++ you would save the pointer and `delete` it to avoid a memory leak).
  - You can also implement BST deletion **iteratively** to reduce auxiliary space from `O(h)` to `O(1)`.
  - Copying the successor's `val` is simple; if nodes carried heavy payloads or external pointers had to remain valid, you would relink node pointers instead of copying `val`.

## F. Step-by-Step Dry Run

Tracing **Example 1:** `root = [5, 3, 6, 2, 4, null, 7]`, `key = 3`

| Step | Call | Comparison | Action | Returned Subtree Root |
|------|------|------------|--------|-----------------------|
| 1 | `deleteNode(5, 3)` | `3 < 5` | Recurse left: `5->left = deleteNode(3, 3)` | waits on step 2 |
| 2 | `deleteNode(3, 3)` | `3 == 3` | Two children (`2` and `4`). Find successor in right subtree `4`: `4->left == NULL`, so `temp = 4`. Set node value `3 -> 4`. Recurse right: `node->right = deleteNode(4, 4)` | waits on step 3 |
| 3 | `deleteNode(4, 4)` | `4 == 4` | `4->left == NULL` -> return `4->right` (`NULL`) | `NULL` |
| 4 | Back at node (now `4`) | — | Sets `node->right = NULL` (keeps `left = 2`) | node `4` |
| 5 | Back at `5` | — | Sets `5->left = 4` (keeps `right = 6`) | node `5` |

Final tree level-order: `[5, 4, 6, 2, null, null, 7]`.

## G. Visual Explanation

```mermaid
flowchart TD
    S["deleteNode(5, 3): 3 < 5, go left"]
    F["Found node 3 (two children: 2 and 4)"]
    I["Find inorder successor: leftmost of right subtree (4)"]
    C["Copy 4 into node 3's value"]
    D["deleteNode(4, 4): left is NULL, return NULL"]
    R["Reconnected tree: [5, 4, 6, 2, null, null, 7]"]

    S --> F
    F --> I
    I --> C
    C --> D
    D --> R
```

Instead of detaching node `3` directly and scrambling both children, we replace its value with its inorder successor `4` and delete the duplicate `4` (which is guaranteed to have no left child).

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 450. Delete Node in a BST
 * Difficulty: Medium
 * Primary Topic: Trees
 * Approach: Recursive BST deletion replacing two-child node with inorder successor
 * Time Complexity: O(h)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/delete-node-in-a-bst/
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
    TreeNode* deleteNode(TreeNode* root, int key) {
        if (root == NULL) return NULL;

        if (key < root->val) {
            root->left = deleteNode(root->left, key);
        }
        else if (key > root->val) {
            root->right = deleteNode(root->right, key);
        }
        else {
            if (root->left == NULL) return root->right;
            if (root->right == NULL) return root->left;

            TreeNode* temp = root->right;

            while (temp->left != NULL) {
                temp = temp->left;
            }

            root->val = temp->val;
            root->right = deleteNode(root->right, temp->val);
        }

        return root;
    }
};
```

### Code Breakdown

- `if (root == NULL) return NULL;` — `key` wasn't found (or tree is empty).
- `if (key < root->val)` / `else if (key > root->val)` — Navigate left or right and reattach the possibly updated child pointer.
- `if (root->left == NULL) return root->right;` — Covers both leaf nodes (returns `NULL`) and nodes with only a right child.
- `if (root->right == NULL) return root->left;` — Covers nodes with only a left child.
- `while (temp->left != NULL) temp = temp->left;` — Finds the inorder successor (minimum node in the right subtree).
- `root->val = temp->val; root->right = deleteNode(root->right, temp->val);` — Overwrites the target's value with the successor's value and removes the original successor node.

## I. Complexity Analysis

- **Time Complexity:** `O(h)` — Searching for `key` walks down one root-to-node path (`h1` steps), finding the inorder successor continues down the same path into the right subtree (`h2` steps), and deleting the successor re-walks that same `h2` segment. Since `h1 + h2 <= h`, total work is `O(h1 + 2 * h2) = O(h)` (`O(log n)` for a balanced BST, `O(n)` worst-case for a skewed BST).
- **Space Complexity:** `O(h)` — For the recursion call stack.

## J. Key Learnings

- **Main DSA concept:** BST structural deletion with the 3-case breakdown (0, 1, or 2 children).
- **Key observation:** In the two-child case, the inorder successor (leftmost node in right subtree) — or symmetrically, the inorder predecessor (rightmost node in left subtree) — always has at most one child.
- **Common mistakes:**
  - Forgetting to assign the recursive return value (`root->left = deleteNode(...)`), which leaves stale pointers.
  - Accidentally searching for `temp->val` from `root` instead of `root->right` (which would delete the newly copied value itself!).
  - Missing memory cleanup (`delete`) in production C++ code.
- **When to reuse this pattern:** Implementing BST-backed ordered sets/maps or modifying trees while preserving sorted invariants.
- **Similar problems:**
  - [Split BST](https://leetcode.com/problems/split-bst/) (Medium)
  - [Insert into a Binary Search Tree](https://leetcode.com/problems/insert-into-a-binary-search-tree/) (Medium)
  - [Search in a Binary Search Tree](https://leetcode.com/problems/search-in-a-binary-search-tree/) (Easy)
