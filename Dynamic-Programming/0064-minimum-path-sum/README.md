# 64. Minimum Path Sum

## A. Problem Overview

- **Problem Number:** 64
- **Title:** Minimum Path Sum
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Dynamic Programming, Matrix
- **LeetCode URL:** https://leetcode.com/problems/minimum-path-sum/
- **Solution Code:** [0064-minimum-path-sum.cpp](./0064-minimum-path-sum.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

---

## B. Understand the Problem

- **What is given?** An `m x n` grid of non-negative integers. Each cell `grid[i][j]` represents the cost of stepping into that cell.
- **What do we need to find?** The minimum possible sum of values along a path from the top-left corner `(0, 0)` to the bottom-right corner `(m - 1, n - 1)`.
- **Conditions / Rules:**
  - From any cell `(i, j)`, you can only move **right** to `(i, j + 1)` or **down** to `(i + 1, j)`.
  - Every value is non-negative (`0 <= grid[i][j] <= 200`).
  - `1 <= m, n <= 200`.
- **Expected output:** A single integer equal to the minimum path sum.

---

## C. Examples

### Example 1

```
Input: grid = [[1,3,1],[1,5,1],[4,2,1]]
Output: 7
Explanation: Because the path 1 → 3 → 1 → 1 → 1 minimizes the sum.
```

### Example 2

```
Input: grid = [[1,2,3],[4,5,6]]
Output: 12
```

*(Optimal path: `1 → 2 → 3 → 6 = 12`. The alternative paths `1 → 2 → 5 → 6 = 14` and `1 → 4 → 5 → 6 = 16` cost more.)*

### Constraints

- `m == grid.length`
- `n == grid[i].length`
- `1 <= m, n <= 200`
- `0 <= grid[i][j] <= 200`

---

## D. Brute Force Approach

Try every valid path from `(0, 0)` to `(m - 1, n - 1)` using recursion/DFS: at each cell, branch right and down, track the running sum, and keep the minimum when reaching the bottom-right corner.

- **Time Complexity:** `O(2^(m + n))` — every path takes `(m - 1) + (n - 1)` steps and chooses between down or right at interior cells.
- **Space Complexity:** `O(m + n)` for the recursion call stack.
- **Why optimization is needed:** For `m = n = 200`, the number of paths is astronomically large, and most paths repeatedly visit the exact same cells and recompute identical subproblems.

---

## E. Optimized Approach

- **Core Observation (Optimal Substructure):** Because you can only move **down** or **right**, the only way to enter cell `(i, j)` is from either the cell **above** `(i - 1, j)` or the cell to the **left** `(i, j - 1)`. So the cheapest path to `(i, j)` must come through whichever of those two neighbors has the smaller minimum path sum.
- **State Definition:** Let `dp[i][j]` be the minimum cost to reach cell `(i, j)` starting from `(0, 0)`.
- **Transition:**
  - Start cell: `dp[0][0] = grid[0][0]`
  - First column (`j = 0`): can only come from above → `dp[i][0] = dp[i - 1][0] + grid[i][0]`
  - First row (`i = 0`): can only come from the left → `dp[0][j] = dp[0][j - 1] + grid[0][j]`
  - Interior cells (`i >= 1, j >= 1`): `dp[i][j] = grid[i][j] + min(dp[i - 1][j], dp[i][j - 1])`
- **Data Structure:** A 2D table `vector<vector<int>> dp(m, vector<int>(n, 0))`.
- **Beginner Intuition:** Think of filling a cost sheet row by row. For the top edge and left edge there is only one route, so just accumulate running totals. For every other cell, simply ask: "Was it cheaper to arrive from above or from the left?" and add today's cell cost.
- **Further Space Optimization Note:** The submitted solution uses a full `O(m * n)` table, which is very clear and leaves `grid` unmodified. Since each row only depends on the row immediately above and the cell to the left, you could optimize space to `O(n)` with a 1D rolling array (or `O(1)` extra space by updating `grid` in place if mutating input is allowed).

---

## F. Step-by-Step Dry Run

Using **Example 1**: `grid = [[1, 3, 1], [1, 5, 1], [4, 2, 1]]` (`m = 3, n = 3`).

| Step | Cell `(i, j)` | `grid[i][j]` | Top `dp[i-1][j]` | Left `dp[i][j-1]` | Formula | `dp[i][j]` |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | `(0, 0)` | 1 | — | — | Base case | **1** |
| 2 | `(1, 0)` | 1 | 1 | — | `1 + 1` | **2** |
| 3 | `(2, 0)` | 4 | 2 | — | `2 + 4` | **6** |
| 4 | `(0, 1)` | 3 | — | 1 | `1 + 3` | **4** |
| 5 | `(0, 2)` | 1 | — | 4 | `4 + 1` | **5** |
| 6 | `(1, 1)` | 5 | 4 | 2 | `5 + min(4, 2)` | **7** |
| 7 | `(1, 2)` | 1 | 5 | 7 | `1 + min(5, 7)` | **6** |
| 8 | `(2, 1)` | 2 | 7 | 6 | `2 + min(7, 6)` | **8** |
| 9 | `(2, 2)` | 1 | 6 | 8 | `1 + min(6, 8)` | **7** |

Final `dp` table:

| | `j = 0` | `j = 1` | `j = 2` |
| --- | --- | --- | --- |
| **`i = 0`** | **1** | **4** | **5** |
| **`i = 1`** | 2 | 7 | **6** |
| **`i = 2`** | 6 | 8 | **7** |

**Answer:** `dp[2][2] = 7` (path `1 → 3 → 1 → 1 → 1`).

---

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: dp[0][0] = grid[0][0]"] --> B["Fill col 0: dp[i][0] = dp[i-1][0] + grid[i][0]"]
    B --> C["Fill row 0: dp[0][j] = dp[0][j-1] + grid[0][j]"]
    C --> D["For i = 1..m-1, j = 1..n-1"]
    D --> E["dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1])"]
    E --> F{"All cells filled?"}
    F -- No --> D
    F -- Yes --> G["Return dp[m-1][n-1]"]
```

*Walkthrough:* After seeding the origin, the first column and first row act as single-direction prefix sums. Every remaining cell combines its own cost with the cheaper of its top and left neighbors until `dp[m - 1][n - 1]` holds the answer.

👉 [Open interactive visualization](./visualization.html)

---

## H. C++ Solution

```cpp
/*
 * Problem: 64. Minimum Path Sum
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: 2D bottom-up DP accumulating minimum path costs
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/minimum-path-sum/
 */

class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> dp(m, vector<int>(n, 0));

        dp[0][0] = grid[0][0];

        for (int i = 1; i < m; i++)
            dp[i][0] = dp[i - 1][0] + grid[i][0];

        for (int j = 1; j < n; j++)
            dp[0][j] = dp[0][j - 1] + grid[0][j];

        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                dp[i][j] = grid[i][j] + min(dp[i - 1][j], dp[i][j - 1]);
            }
        }

        return dp[m - 1][n - 1];
    }
};
```

### Line-by-Line Explanation

- `int m = grid.size(); int n = grid[0].size();` — Reads grid dimensions (`m` rows, `n` columns).
- `vector<vector<int>> dp(m, vector<int>(n, 0));` — Creates the DP table storing minimum cost to each cell.
- `dp[0][0] = grid[0][0];` — Base case at the starting cell.
- First loop (`i = 1..m-1`) — Accumulates prefix sums down the first column since you can only enter from above.
- Second loop (`j = 1..n-1`) — Accumulates prefix sums across the first row since you can only enter from the left.
- Nested loop (`i = 1..m-1`, `j = 1..n-1`) — Applies the recurrence: pick the cheaper predecessor (`top` or `left`) and add `grid[i][j]`.
- `return dp[m - 1][n - 1];` — Returns the minimum cost to reach the bottom-right cell.

---

## I. Complexity Analysis

- **Time Complexity:** `O(m * n)` — We initialize and compute each of the `m * n` cells in the DP table exactly once, doing `O(1)` work per cell.
- **Space Complexity:** `O(m * n)` — We allocate a 2D `dp` vector of size `m x n`. *(Can be reduced to `O(n)` with a 1D rolling row or `O(1)` extra space in-place.)*

---

## J. Key Learnings

- **Main DSA Concept:** 2D Grid Bottom-Up Dynamic Programming.
- **Key Observation:** Restricted movement (only down and right) creates a DAG with no cycles, so every cell depends strictly on already-computed top and left neighbors.
- **Common Mistakes:**
  - Forgetting to initialize the first row and first column separately (causing out-of-bounds access or wrong `min(..., 0)` comparisons).
  - Initializing `dp` with `0` and accidentally taking `min` with an uncomputed cell.
  - Confusing grid DP (minimize path sum) with Dijkstra — Dijkstra is only required if movement can go up/left as well.
- **When to Reuse This Pattern:** Any grid path problem with acyclic movement (down/right) asking for min/max cost, number of ways, or feasibility.
- **Similar Problems:**
  - [Unique Paths](https://leetcode.com/problems/unique-paths/) (Medium)
  - [Dungeon Game](https://leetcode.com/problems/dungeon-game/) (Hard)
  - [Cherry Pickup](https://leetcode.com/problems/cherry-pickup/) (Hard)
  - [Minimum Path Cost in a Grid](https://leetcode.com/problems/minimum-path-cost-in-a-grid/) (Medium)
