# 96. Unique Binary Search Trees

## A. Problem Overview

- **Problem Number:** 96
- **Title:** Unique Binary Search Trees
- **Difficulty:** Medium
- **Topics & Patterns:** Math, Dynamic Programming, Tree, Binary Search Tree, Binary Tree
- **LeetCode URL:** https://leetcode.com/problems/unique-binary-search-trees/
- **Solution Code:** [0096-unique-binary-search-trees.cpp](./0096-unique-binary-search-trees.cpp)

---

## B. Understand the Problem

- **What is given?** A positive integer `n`.
- **What do we need to find?** The number of **structurally unique** Binary Search Trees (BSTs) containing the exact values `1` through `n`.
- **Conditions / Rules:**
  - Every tree obeys the BST invariant: left subtree values `< root <` right subtree values.
  - Two trees are considered different if their shapes (or node placements) differ.
  - `1 <= n <= 19`.
- **Expected output:** A single integer equal to the total count of unique BSTs (which turns out to be the `n`-th **Catalan number**).

---

## C. Examples

### Example 1

```
Input: n = 3
Output: 5
```

*(With values `{1, 2, 3}`:*
- *Root `1`: 0 nodes left, 2 nodes right → `1 * 2 = 2` trees*
- *Root `2`: 1 node left, 1 node right → `1 * 1 = 1` tree*
- *Root `3`: 2 nodes left, 0 nodes right → `2 * 1 = 2` trees*
- *Total = `2 + 1 + 2 = 5`.)*

### Example 2

```
Input: n = 1
Output: 1
```

*(Only a single-node tree with root `1`.)*

### Constraints

- `1 <= n <= 19`

---

## D. Brute Force Approach

Recursively pick every possible root `j` from `1` to `i`, count the unique BSTs in the left range `[1, j - 1]` and right range `[j + 1, i]`, multiply them, and sum over all `j`.

- **Time Complexity:** Exponential — approximately `O(4^n / n^(3/2))` (proportional to the Catalan numbers themselves) due to repeating subproblems of identical subtree sizes.
- **Space Complexity:** `O(n)` recursion stack depth.
- **Why optimization is needed:** The count only depends on how many nodes are in a subtree, **not** their actual values (`{4, 5, 6}` forms the exact same number of BSTs as `{1, 2, 3}`). Without caching by size, we recompute the same counts massively.

---

## E. Optimized Approach

- **Core Observation:** If a BST has `i` sorted nodes and we pick the `j`-th smallest node (`1 <= j <= i`) as the **root**:
  - The left subtree gets `j - 1` smaller nodes → `dp[j - 1]` possible structures.
  - The right subtree gets `i - j` larger nodes → `dp[i - j]` possible structures.
  - Since left and right choices are completely independent, root `j` produces `dp[j - 1] * dp[i - j]` unique BSTs.
- **Recurrence (Catalan Numbers):**
  ```
  dp[0] = 1   (empty tree — 1 structural way)
  dp[1] = 1   (single node)
  dp[i] = sum over j = 1..i of (dp[j - 1] * dp[i - j])
  ```
- **Data Structure:** A 1D array `vector<int> dp(n + 1, 0)`.
- **Beginner Intuition:** Split `i` sorted items into "left group" and "right group" around a chosen root. Because any sorted block of `k` distinct numbers has the exact same BST shapes as `1..k`, you only care about the **sizes** of the two sides, and multiply their counts!
- **Mathematical Alternative Note:** The `n`-th Catalan number can also be computed directly in `O(n)` time and `O(1)` space using `C_n = C_{n-1} * 2 * (2n - 1) / (n + 1)` (with `long long` to avoid intermediate multiplication overflow). The DP approach here is easier to derive, safer from overflow for `n <= 19`, and takes well under a millisecond (`19^2` steps).

---

## F. Step-by-Step Dry Run

Using **Example 1**: `n = 3`.

Base initialization: `dp = [1, 1, 0, 0]`.

| Total nodes `i` | Chosen root `j` | Left size `j - 1` | Right size `i - j` | Term `dp[j - 1] * dp[i - j]` | Running `dp[i]` |
| --- | --- | --- | --- | --- | --- |
| 2 | 1 | 0 | 1 | `dp[0] * dp[1] = 1 * 1 = 1` | 1 |
| 2 | 2 | 1 | 0 | `dp[1] * dp[0] = 1 * 1 = 1` | **2** |
| 3 | 1 | 0 | 2 | `dp[0] * dp[2] = 1 * 2 = 2` | 2 |
| 3 | 2 | 1 | 1 | `dp[1] * dp[1] = 1 * 1 = 1` | 3 |
| 3 | 3 | 2 | 0 | `dp[2] * dp[0] = 2 * 1 = 2` | **5** |

Final array: `dp = [1, 1, 2, 5]`.

**Final Output:** `dp[3] = 5`.

---

## G. Visual Explanation

```mermaid
flowchart TD
    T["BST with i nodes"] --> R["Choose root j (1 to i)"]
    R --> L["Left subtree: j - 1 nodes -> dp[j - 1] ways"]
    R --> RI["Right subtree: i - j nodes -> dp[i - j] ways"]
    L --> M["Multiply: dp[j - 1] * dp[i - j]"]
    RI --> M
    M --> S["Sum across all j = 1..i into dp[i]"]
```

*Walkthrough:* For each tree size `i` from `2` to `n`, every root choice `j` splits the remaining `i - 1` nodes into a left count and a right count. Multiplying those two independent counts and summing over all roots yields `dp[i]`.

---

## H. C++ Solution

```cpp
/*
 * Problem: 96. Unique Binary Search Trees
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: 1D bottom-up DP computing Catalan numbers
 * Time Complexity: O(n^2)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/unique-binary-search-trees/
 */

class Solution {
public:
    int numTrees(int n) {
        vector<int> dp(n + 1, 0);
        dp[0] = 1;
        dp[1] = 1;

        for (int i = 2; i <= n; i++) {
            for (int j = 1; j <= i; j++) {
                dp[i] += dp[j - 1] * dp[i - j];
            }
        }

        return dp[n];
    }
};
```

### Line-by-Line Explanation

- `vector<int> dp(n + 1, 0);` — Creates the DP array holding unique BST counts for sizes `0..n`.
- `dp[0] = 1; dp[1] = 1;` — Base cases. Setting `dp[0] = 1` is critical because an empty subtree contributes a factor of `1` (neutral element for multiplication), not `0`.
- `for (int i = 2; i <= n; i++)` — Builds answers bottom-up by total node count `i`.
- `for (int j = 1; j <= i; j++)` — Tries every node rank `j` as the root.
- `dp[i] += dp[j - 1] * dp[i - j];` — Multiplies the independent left-subtree count and right-subtree count and accumulates into `dp[i]`.
- `return dp[n];` — Returns the `n`-th Catalan number.

---

## I. Complexity Analysis

- **Time Complexity:** `O(n^2)` — Outer loop runs `n - 1` times and inner loop runs up to `i` times, performing `n(n + 1)/2 - 1` multiplications/additions.
- **Space Complexity:** `O(n)` — A single 1D vector of size `n + 1`.

---

## J. Key Learnings

- **Main DSA Concept:** Catalan Number DP / Structural Counting via Root Partitioning.
- **Key Observation:** The number of unique BSTs on any `k` distinct sorted values is identical — only the **cardinality** matters.
- **Common Mistakes:**
  - Setting `dp[0] = 0` instead of `1`, which zeroes out every product where a subtree is empty.
  - Trying to add `dp[j - 1] + dp[i - j]` instead of multiplying (independent choices multiply, disjoint cases sum).
  - Forgetting that `dp[1]` is accessed when `n = 1` — here `vector<int> dp(n + 1, 0)` has size `2`, so `dp[1] = 1` is always valid since `n >= 1`.
- **When to Reuse This Pattern:** Any problem counting valid binary trees, balanced parentheses, polygon triangulations, or non-crossing handshakes (all yield Catalan numbers).
- **Similar Problems:**
  - [Unique Binary Search Trees II](https://leetcode.com/problems/unique-binary-search-trees-ii/) (Medium)
