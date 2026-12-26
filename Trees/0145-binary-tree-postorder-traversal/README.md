# 145. Binary Tree Postorder Traversal

## A. Problem Overview

- **Problem Number:** 145
- **Title:** Binary Tree Postorder Traversal
- **Difficulty:** Easy
- **Topics & Patterns:** Stack, Tree, Depth-First Search, Binary Tree
- **LeetCode URL:** [https://leetcode.com/problems/binary-tree-postorder-traversal/](https://leetcode.com/problems/binary-tree-postorder-traversal/)
- **C++ Solution:** [0145-binary-tree-postorder-traversal.cpp](./0145-binary-tree-postorder-traversal.cpp)

## B. Understand the Problem

- **What is given?** The `root` pointer of a binary tree (which may be `nullptr`).
- **What do we need to find?** The values of all nodes listed in **postorder** sequence.
- **Conditions:** Postorder always visits nodes in the order **Left Subtree -> Right Subtree -> Root** recursively for every node.
- **Expected output:** A `vector<int>` containing the visited node values (empty vector if `root` is null).

## C. Examples

### Example 1

```
Input: root = [1,null,2,3]
Output: [3,2,1]
```

- **Why:** Node `1` waits for its right child `2`, which waits for its left child `3`. They finish bottom-up: `3`, then `2`, then `1`.

### Example 2

```
Input: root = [1,2,3,4,5,null,8,null,null,6,7,9]
Output: [4,6,7,5,2,9,8,3,1]
```

- **Why:** Finish the left subtree of `1` (`4`, then `6, 7, 5`, then `2`), then the right subtree (`9, 8, 3`), and finally the root `1`.

### Example 3

```
Input: root = []
Output: []
```

- **Why:** An empty tree has no nodes.

### Example 4

```
Input: root = [1]
Output: [1]
```

- **Why:** A single node is trivially visited after its empty left and right subtrees.

### Constraints

- The number of the nodes in the tree is in the range `[0, 100]`.
- `-100 <= Node.val <= 100`
- **Follow up:** Recursive solution is trivial, could you do it iteratively?

## D. Brute Force Approach

Any traversal must visit every node at least once, so there is no slower brute-force version — the standard recursive postorder DFS already runs in optimal `O(n)` time.

## E. Optimized Approach

The submitted solution uses **recursive DFS postorder traversal** with a `std::function` lambda capturing `ans` by reference.

- **Main observation:** Process both subtrees completely before recording the current node:
  1. Recurse on `node->left`
  2. Recurse on `node->right`
  3. Record `node->val`
- **Data structures:** `vector<int> ans` plus the implicit recursion call stack.
- **Why it works:** By delaying `push_back(node->val)` until both recursive calls return, every child is guaranteed to appear before its parent.
- **Note on alternatives & submitted code:**
  - **Iterative follow-up:** Either do a modified preorder (`Root -> Right -> Left`) with a stack and reverse the result, or use a single stack with a `prev` pointer tracking the last visited node. Both take `O(n)` time and `O(h)` space.
  - **Morris postorder:** Achieves `O(1)` extra space by reversing right edges temporarily, though it is much trickier to implement.
  - As in LeetCode 144, a plain private helper method avoids the small type-erasure overhead of `std::function`.

## F. Step-by-Step Dry Run

Tracing **Example 2:** `root = [1, 2, 3, 4, 5, null, 8, null, null, 6, 7, 9]`

| Step | Node Finished | Why It Finishes Now | `ans` After Push |
|------|---------------|---------------------|------------------|
| 1 | `4` | Both children are null | `[4]` |
| 2 | `6` | Both children are null | `[4, 6]` |
| 3 | `7` | Both children are null | `[4, 6, 7]` |
| 4 | `5` | Left (`6`) and right (`7`) finished | `[4, 6, 7, 5]` |
| 5 | `2` | Left (`4`) and right (`5`) finished | `[4, 6, 7, 5, 2]` |
| 6 | `9` | Both children are null | `[4, 6, 7, 5, 2, 9]` |
| 7 | `8` | Left (`9`) finished, right is null | `[4, 6, 7, 5, 2, 9, 8]` |
| 8 | `3` | Left is null, right (`8`) finished | `[4, 6, 7, 5, 2, 9, 8, 3]` |
| 9 | `1` | Left (`2`) and right (`3`) finished | `[4, 6, 7, 5, 2, 9, 8, 3, 1]` |

Final output: `[4, 6, 7, 5, 2, 9, 8, 3, 1]`.

## G. Visual Explanation

```mermaid
flowchart TD
    N1["1 (visit 9th)"]
    N2["2 (visit 5th)"]
    N3["3 (visit 8th)"]
    N4["4 (visit 1st)"]
    N5["5 (visit 4th)"]
    N6["6 (visit 2nd)"]
    N7["7 (visit 3rd)"]
    N8["8 (visit 7th)"]
    N9["9 (visit 6th)"]

    N1 --> N2
    N1 --> N3
    N2 --> N4
    N2 --> N5
    N5 --> N6
    N5 --> N7
    N3 --> N8
    N8 --> N9
```

Postorder records each node right before recursion **exits** it — after both its left and right subtrees are completely done. The root `1` is always visited last.

## H. C++ Solution

```cpp
/*
 * Problem: 145. Binary Tree Postorder Traversal
 * Difficulty: Easy
 * Primary Topic: Trees
 * Approach: Recursive DFS postorder traversal (left, right, root)
 * Time Complexity: O(n)
 * Space Complexity: O(h)
 * Link: https://leetcode.com/problems/binary-tree-postorder-traversal/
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
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> ans;
        function<void(TreeNode*)> df=[&](TreeNode* node){
            if(!node) return;
            df(node->left);
            df(node->right);
            ans.push_back(node->val);
            };

        df(root);
        return ans;
    }
};
```

### Code Breakdown

- `vector<int> ans;` — Stores the resulting postorder sequence.
- `function<void(TreeNode*)> df = [&](TreeNode* node)` — Recursive lambda capturing `ans` and itself by reference.
- `if (!node) return;` — Stops recursion at null pointers.
- `df(node->left); df(node->right);` — Completely traverse both child subtrees first.
- `ans.push_back(node->val);` — Visit the **root** last (after both children).
- `df(root); return ans;` — Runs traversal from `root` and returns the result.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — Every node is visited once and pushed into `ans` in `O(1)` amortized time.
- **Space Complexity:** `O(h)` auxiliary space for the recursion stack, where `h` is the tree height (`O(log n)` balanced, `O(n)` skewed). Including the output array `ans`, total space is `O(n)`.

## J. Key Learnings

- **Main DSA concept:** Depth-First Search (DFS) postorder traversal (**Left -> Right -> Root**).
- **Key observation:** Postorder is **reverse** of `(Root -> Right -> Left)` preorder — a handy trick for writing a super clean iterative version.
- **Common mistakes:**
  - Confusing postorder with inorder when moving the `push_back` line.
  - In iterative postorder, popping a parent before its right child has been visited.
- **When to reuse this pattern:** Bottom-up tree computations — freeing/deleting a tree, computing subtree height/size/sum, evaluating expression trees, or tree DP (like Diameter and Maximum Path Sum).
- **Similar problems:**
  - [Binary Tree Inorder Traversal](https://leetcode.com/problems/binary-tree-inorder-traversal/) (Easy)
  - [Binary Tree Preorder Traversal](https://leetcode.com/problems/binary-tree-preorder-traversal/) (Easy)
  - [N-ary Tree Postorder Traversal](https://leetcode.com/problems/n-ary-tree-postorder-traversal/) (Easy)
  - [Minimum Fuel Cost to Report to the Capital](https://leetcode.com/problems/minimum-fuel-cost-to-report-to-the-capital/) (Medium)
