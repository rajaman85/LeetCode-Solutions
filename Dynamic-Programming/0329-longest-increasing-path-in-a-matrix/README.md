# 329. Longest Increasing Path in a Matrix

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 329 |
| **Title** | Longest Increasing Path in a Matrix |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, Dynamic Programming, DFS, Memoization, Matrix, DAG / Topological Sort |
| **LeetCode URL** | [https://leetcode.com/problems/longest-increasing-path-in-a-matrix/](https://leetcode.com/problems/longest-increasing-path-in-a-matrix/) |
| **C++ Solution** | [0329-longest-increasing-path-in-a-matrix.cpp](./0329-longest-increasing-path-in-a-matrix.cpp) |

## B. Understand the Problem

- **What is given?** An `m x n` grid of non-negative integers `matrix`.
- **What do we need to find?** The length of the longest **strictly increasing** path inside the grid.
- **Constraints & rules:**
  - You can move in 4 directions only: up, down, left, right (no diagonals, no wrap-around).
  - Every next cell must have a value **strictly greater** (`>`) than the current cell.
  - `m == matrix.length`, `n == matrix[i].length`
  - `1 <= m, n <= 200`
  - `0 <= matrix[i][j] <= 2^31 - 1`
- **Expected output:** A single integer — the length of the longest strictly increasing path.

## C. Examples

### Example 1

```text
Input: matrix = [[9,9,4],[6,6,8],[2,1,1]]
Output: 4
Explanation: The longest increasing path is [1, 2, 6, 9].
```

### Example 2

```text
Input: matrix = [[3,4,5],[3,2,6],[2,2,1]]
Output: 4
Explanation: The longest increasing path is [3, 4, 5, 6]. Moving diagonally is not allowed.
```

### Example 3

```text
Input: matrix = [[1]]
Output: 1
```

**Why Example 2 gives 4:** Starting at `(0,0) = 3`, you go right to `4`, right to `5`, then down to `6`. Even though `1 -> 2 -> 3 -> 4 -> 5 -> 6` looks tempting, moving from `(2,2)=1` to `(1,1)=2` is diagonal and forbidden.

## D. Brute Force Approach

Run plain DFS from every cell `(i, j)`, recursively exploring all 4 strictly larger neighbors without caching results.

- **Time Complexity:** Exponential — in the worst case (e.g., a snake/grid with strictly increasing values), paths overlap heavily and reach up to `O(4^(m*n))` calls in theory (though bounded by strictly increasing order, still far too slow on `200 x 200`).
- **Space Complexity:** `O(m * n)` — recursion stack depth.
- **Why optimize?** The longest increasing path starting at cell `(x, y)` **never changes**, no matter how you arrived at `(x, y)`.

## E. Optimized Approach

### Main Observation (Implicit DAG + Memoized DFS)

Treat each cell as a node in a graph with directed edges from `(i, j)` to any orthogonal neighbor `(x, y)` where `matrix[x][y] > matrix[i][j]`.

Because values must **strictly increase** along every edge, **cycles are impossible**! The matrix is automatically a **Directed Acyclic Graph (DAG)**.

That gives us two huge wins:
1. We do **not** need a `visited` set to prevent cycles.
2. We can cache `dp[i][j]` = length of the longest strictly increasing path **starting at** `(i, j)`.

```text
dp[i][j] = 1 + max(dfs(x, y))  for all valid neighbors (x, y) with matrix[x][y] > matrix[i][j]
```

If no neighbor is strictly larger, `dp[i][j] = 1` (the cell by itself).

### Compact Direction Trick

`int dir[5] = {-1, 0, 1, 0, -1};` encodes all four orthogonal moves as `(dir[k], dir[k+1])` for `k = 0..3`:
- `(-1, 0)` up, `(0, 1)` right, `(1, 0)` down, `(0, -1)` left.

### Beginner Intuition

Think of water flowing **uphill** on a terrain map. Once you know the longest uphill trail starting from a specific hilltop, you can write that number on the map so nobody ever has to hike from that hilltop again.

*(Alternative: Kahn's topological sort BFS starting from local maxima/minima achieves the same `O(m * n)` time without recursion stack risk.)*

## F. Step-by-Step Dry Run

Trace on **Example 1**:

```text
matrix =
  [9, 9, 4]
  [6, 6, 8]
  [2, 1, 1]
```

The outer loop calls `dfs(i, j)` row by row:

| Outer Call `(i, j)` | Value | Larger Neighbors Explored | Recursive / Cached Values | `dp[i][j]` Set | Running `ans` |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `(0, 0)` | `9` | none | — | `1` | `1` |
| `(0, 1)` | `9` | none | — | `1` | `1` |
| `(0, 2)` | `4` | `(0,1)=9`, `(1,2)=8` | `dp[0][1]=1` (cached), `dfs(1,2)` → `dp[1][2]=1` | `1 + max(1, 1) = 2` | `2` |
| `(1, 0)` | `6` | `(0,0)=9` | `dp[0][0]=1` (cached) | `1 + 1 = 2` | `2` |
| `(1, 1)` | `6` | `(0,1)=9`, `(1,2)=8` | `dp[0][1]=1`, `dp[1][2]=1` (both cached) | `1 + max(1, 1) = 2` | `2` |
| `(1, 2)` | `8` | already cached | returns `dp[1][2]=1` | `1` | `2` |
| `(2, 0)` | `2` | `(1,0)=6` | `dp[1][0]=2` (cached) | `1 + 2 = 3` | `3` |
| `(2, 1)` | `1` | `(1,1)=6`, `(2,0)=2` | `dp[1][1]=2`, `dp[2][0]=3` (both cached) | `1 + max(2, 3) = 4` | **`4`** |
| `(2, 2)` | `1` | `(1,2)=8` | `dp[1][2]=1` (cached) | `1 + 1 = 2` | `4` |

Final `dp` table:

```text
  [1, 1, 2]
  [2, 2, 1]
  [3, 4, 2]
```

Return `ans = 4` (corresponding to `1 -> 2 -> 6 -> 9`).

## G. Visual Explanation

```mermaid
flowchart LR
    C21["(2,1) val=1 [dp=4]"] --> C20["(2,0) val=2 [dp=3]"]
    C21 --> C11["(1,1) val=6 [dp=2]"]
    C20 --> C10["(1,0) val=6 [dp=2]"]
    C10 --> C00["(0,0) val=9 [dp=1]"]
    C11 --> C01["(0,1) val=9 [dp=1]"]
    C11 --> C12["(1,2) val=8 [dp=1]"]
    C22["(2,2) val=1 [dp=2]"] --> C12
    C02["(0,2) val=4 [dp=2]"] --> C01
    C02 --> C12
```

Every edge goes strictly uphill, forming a DAG. The longest chain is `(2,1)=1 -> (2,0)=2 -> (1,0)=6 -> (0,0)=9` (length `4`).

## H. C++ Solution

```cpp
/*
 * Problem: 329. Longest Increasing Path in a Matrix
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: DFS with 2D memoization on strictly increasing paths
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/longest-increasing-path-in-a-matrix/
 */

class Solution {
public:
    int m, n;
    vector<vector<int>> dp;
    int dir[5] = {-1, 0, 1, 0, -1};

    int dfs(vector<vector<int>>& matrix, int i, int j) {
        if (dp[i][j]) return dp[i][j];

        dp[i][j] = 1;

        for (int k = 0; k < 4; k++) {
            int x = i + dir[k];
            int y = j + dir[k + 1];

            if (x >= 0 && y >= 0 && x < m && y < n &&
                matrix[x][y] > matrix[i][j]) {
                dp[i][j] = max(dp[i][j], 1 + dfs(matrix, x, y));
            }
        }

        return dp[i][j];
    }

    int longestIncreasingPath(vector<vector<int>>& matrix) {
        m = matrix.size();
        n = matrix[0].size();

        dp.assign(m, vector<int>(n, 0));

        int ans = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                ans = max(ans, dfs(matrix, i, j));
            }
        }

        return ans;
    }
};
```

### Code Breakdown

- `if (dp[i][j]) return dp[i][j];` works cleanly because every cell has path length at least `1`, so `0` unambiguously means "uncomputed."
- `dp[i][j] = 1;` sets the base path length (just the cell itself).
- `dir[5] = {-1, 0, 1, 0, -1};` generates all 4 orthogonal neighbor offsets in one tight loop.
- `matrix[x][y] > matrix[i][j]` enforces strict increase, preventing cycles and eliminating the need for a `visited` array.
- The nested loop in `longestIncreasingPath` tries every cell as a starting point and tracks the global maximum.

## I. Complexity Analysis

- **Time Complexity:** `O(m * n)` — each of the `m * n` cells is fully computed at most once, and each computation checks only 4 neighbors (constant work). Subsequent visits return `dp[i][j]` in `O(1)`.
- **Space Complexity:** `O(m * n)` — the `dp` memoization table plus up to `O(m * n)` recursion stack depth in the worst case (a strictly increasing snake filling the whole grid).

## J. Key Learnings

- **Main DSA Concept:** Top-down DP (Memoized DFS) on an implicit DAG.
- **Key Observation:** Strict inequality (`>`) guarantees acyclicity — no `visited` tracking needed!
- **Common Mistakes:**
  - Using `>=` instead of `>` (allows infinite loops between equal neighbors).
  - Running un-memoized DFS from every cell (TLE on large grids).
  - Using a `visited` array with memoization when non-strict moves exist (Wait: with strict moves you don't need `visited` at all!).
- **When to Reuse This Pattern:** Any grid/graph longest-path problem with a strict monotonic transition rule (increasing values, decreasing heights, topological order).
- **Similar Problems:**
  - [Number of Increasing Paths in a Grid](https://leetcode.com/problems/number-of-increasing-paths-in-a-grid/) (Hard)
