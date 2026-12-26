# 2088. Count Fertile Pyramids in a Land

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem #** | 2088 |
| **Title** | Count Fertile Pyramids in a Land |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, Dynamic Programming, Matrix, 2D Grid DP |
| **LeetCode URL** | [Count Fertile Pyramids in a Land](https://leetcode.com/problems/count-fertile-pyramids-in-a-land/) |
| **C++ Solution** | [2088-count-fertile-pyramids-in-a-land.cpp](./2088-count-fertile-pyramids-in-a-land.cpp) |

---

## B. Understand the Problem

- **What is given?** An `m x n` binary matrix `grid` where `1` means fertile and `0` means barren (cells outside the grid are treated as barren).
- **What to find?** The total number of **pyramidal** and **inverse pyramidal** plots made entirely of fertile (`1`) cells.
- **Conditions:**
  - A plot must contain **more than 1 cell** (so height `h >= 2`; a single `1` cell does **not** count).
  - A **normal pyramid** with apex `(r, c)` and height `h` covers rows `r` through `r + h - 1`, widening by 1 cell on both left and right per row down: width `1, 3, 5, ..., 2h - 1`.
  - An **inverse pyramid** with apex `(r, c)` and height `h` covers rows `r - h + 1` through `r`, widening upward by 1 cell on both sides per row up.
- **Expected output:** A single integer giving the combined count of both normal and inverse pyramids.

---

## C. Examples

### Example 1
```text
Input: grid = [[0,1,1,0],[1,1,1,1]]
Output: 2
Explanation: The 2 possible pyramidal plots are shown in blue and red respectively.
There are no inverse pyramidal plots in this grid.
Hence total number of pyramidal and inverse pyramidal plots is 2 + 0 = 2.
```
Apex `(0, 1)` forms a height-2 pyramid using `(0,1), (1,0), (1,1), (1,2)`. Apex `(0, 2)` forms another using `(0,2), (1,1), (1,2), (1,3)`.

### Example 2
```text
Input: grid = [[1,1,1],[1,1,1]]
Output: 2
Explanation: The pyramidal plot is shown in blue, and the inverse pyramidal plot is shown in red.
Hence the total number of plots is 1 + 1 = 2.
```
One normal pyramid with apex `(0, 1)` and one inverse pyramid with apex `(1, 1)`.

### Example 3
```text
Input: grid = [[1,1,1,1,0],[1,1,1,1,1],[1,1,1,1,1],[0,1,0,0,1]]
Output: 13
Explanation: There are 7 pyramidal plots, 3 of which are shown in the 2nd and 3rd figures.
There are 6 inverse pyramidal plots, 2 of which are shown in the last figure.
The total number of plots is 7 + 6 = 13.
```

### Constraints
- `m == grid.length`
- `n == grid[i].length`
- `1 <= m, n <= 1000`
- `1 <= m * n <= 10^5`
- `grid[i][j]` is either `0` or `1`.

---

## D. Brute Force Approach

1. For every fertile cell `(r, c)`, try expanding a normal pyramid downward row by row (`h = 2, 3, ...`), scanning all `2h - 1` cells on each new base row to verify they are all `1` and inside the grid.
2. Repeat the same expansion upward for inverse pyramids.
3. Increment the total count for every valid height `h >= 2`.

- **Time Complexity:** $O(m \cdot n \cdot \min(m, n)^2)$
- **Space Complexity:** $O(1)$
- **Why optimization is needed:** Checking each base row from scratch repeats massive overlapping checks across neighboring apexes. A pyramid of height `h` at `(i, j)` exists iff the three cells right below it each anchor pyramids of height at least `h - 1`!

---

## E. Optimized Approach

- **Main Observation (Recursive Pyramid Structure):**
  For a **normal (upward-pointing) pyramid** with apex at `(i, j)` where `grid[i][j] == 1`:
  - The pyramid contains `(i, j)` plus the overlapping union of three sub-pyramids directly underneath:
    - down-left: `(i + 1, j - 1)`
    - down: `(i + 1, j)`
    - down-right: `(i + 1, j + 1)`
  - Therefore, the **maximum height** `dp[i][j]` of a normal pyramid anchored at `(i, j)` is:
    `dp[i][j] = 1 + min(dp[i + 1][j - 1], dp[i + 1][j], dp[i + 1][j + 1])`
    (If `(i, j)` is on the bottom row or left/right border, `dp[i][j] = 1`.)
  - **Counting pyramids at `(i, j)`:** If the maximum height is `h`, then heights `2, 3, ..., h` are all valid—so `(i, j)` is the apex of exactly **`h - 1`** valid pyramids!
- **Inverse Pyramids (Second Pass):**
  Reset `dp` to `0` and sweep **top-to-bottom** (`i = 0` to `m - 1`), reading from the row directly **above**:
  `dp[i][j] = 1 + min(dp[i - 1][j - 1], dp[i - 1][j], dp[i - 1][j + 1])`
  and again add `dp[i][j] - 1`.
- **Data Structures:** A single `m x n` integer matrix `dp` reused across both passes. (Space could be further reduced to $O(n)$ with two rolling 1D rows, or $O(1)$ extra space if mutating `grid` were allowed, though keeping `grid` intact with `dp` is clean and safe.)

---

## F. Step-by-Step Dry Run

Trace on **Example 1**: `grid = [[0, 1, 1, 0], [1, 1, 1, 1]]` (`m = 2, n = 4`).

### Pass 1: Normal Pyramids (rows `i = 1` down to `0`)
| `(i, j)` | `grid[i][j]` | Bottom-3 DP values | `dp[i][j]` (max height) | Added `dp[i][j] - 1` | Running `ans` |
| :---: | :---: | :---: | :---: | :---: | :---: |
| `(1, 0..3)` | `1, 1, 1, 1` | Out of bounds (`i+1 == m`) | `1, 1, 1, 1` | `0, 0, 0, 0` | `0` |
| `(0, 0)` | `0` | — | `0` | `0` | `0` |
| `(0, 1)` | `1` | `dp[1][0..2] = (1, 1, 1)` | `1 + 1 = 2` | `1` | **`1`** |
| `(0, 2)` | `1` | `dp[1][1..3] = (1, 1, 1)` | `1 + 1 = 2` | `1` | **`2`** |
| `(0, 3)` | `0` | — | `0` | `0` | `2` |

### Pass 2: Inverse Pyramids (`dp` reset, rows `i = 0` to `1`)
| `(i, j)` | `grid[i][j]` | Top-3 DP values | `dp[i][j]` (max height) | Added `dp[i][j] - 1` | Running `ans` |
| :---: | :---: | :---: | :---: | :---: | :---: |
| `(0, 0..3)` | `0, 1, 1, 0` | Out of bounds (`i == 0`) | `0, 1, 1, 0` | `0, 0, 0, 0` | `2` |
| `(1, 0)` | `1` | Boundary (`j == 0`) | `1` | `0` | `2` |
| `(1, 1)` | `1` | `dp[0][0..2] = (0, 1, 1)` | `1 + 0 = 1` | `0` | `2` |
| `(1, 2)` | `1` | `dp[0][1..3] = (1, 1, 0)` | `1 + 0 = 1` | `0` | `2` |
| `(1, 3)` | `1` | Boundary (`j == n - 1`) | `1` | `0` | `2` |

Final answer: `ans = 2`. Exact match!

---

## G. Visual Explanation

```mermaid
flowchart TD
    A["Init ans = 0, dp[m][n] = 0"] --> B["Pass 1: Normal pyramids (i = m-1 down to 0)"]
    B --> C["If grid[i][j] == 1: dp[i][j] = 1 + min(3 cells below)"]
    C --> D["ans += dp[i][j] - 1"]
    D --> E["Reset dp[m][n] = 0"]
    E --> F["Pass 2: Inverse pyramids (i = 0 to m-1)"]
    F --> G["If grid[i][j] == 1: dp[i][j] = 1 + min(3 cells above)"]
    G --> H["ans += dp[i][j] - 1"]
    H --> I["Return ans"]
```

**Walkthrough:** Checking just three neighboring DP values guarantees every row below (or above) has the exact required width of consecutive `1`s—turning a quadratic shape scan into a constant-time recurrence per cell.

---

## H. C++ Solution

```cpp
/*
 * Problem: 2088. Count Fertile Pyramids in a Land
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Two-pass 2D DP for upward and downward pyramids
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/count-fertile-pyramids-in-a-land/
 */

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        int ans = 0;
        vector<vector<int>> dp(m, vector<int>(n, 0));

        for (int i = m - 1; i >= 0; i--) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    dp[i][j] = 1;

                    if (i + 1 < m && j > 0 && j + 1 < n) {
                        dp[i][j] += min({
                            dp[i + 1][j - 1],
                            dp[i + 1][j],
                            dp[i + 1][j + 1]
                        });
                    }

                    ans += dp[i][j] - 1;
                }
            }
        }

        dp.assign(m, vector<int>(n, 0));

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    dp[i][j] = 1;

                    if (i > 0 && j > 0 && j + 1 < n) {
                        dp[i][j] += min({
                            dp[i - 1][j - 1],
                            dp[i - 1][j],
                            dp[i - 1][j + 1]
                        });
                    }

                    ans += dp[i][j] - 1;
                }
            }
        }

        return ans;
    }
};
```

### Code Breakdown
- **Pass 1 (`for i = m - 1 down to 0`)** — Computes maximum normal pyramid height rooted at each `(i, j)`. Boundary cells can only form height `1`, contributing `1 - 1 = 0`.
- **`min({dp[i+1][j-1], dp[i+1][j], dp[i+1][j+1]})`** — Uses initializer-list `std::min` (C++11) to take the bottleneck height among the three child pyramids directly beneath `(i, j)`.
- **`ans += dp[i][j] - 1;`** — Subtracts `1` to exclude the invalid single-cell pyramid of height `1`.
- **`dp.assign(m, vector<int>(n, 0));`** — Resets `dp` cleanly before the second pass.
- **Pass 2 (`for i = 0 to m - 1`)** — Mirrors Pass 1 upside-down to count inverse pyramids.

---

## I. Complexity Analysis

- **Time Complexity: $O(m \cdot n)$**
  Two simple nested loops visit every cell of the `m x n` grid with $O(1)$ work per cell. (Since $m \cdot n \le 10^5$, this runs in milliseconds.)
- **Space Complexity: $O(m \cdot n)$**
  Allocates one auxiliary `m x n` DP table (leaving the input `grid` unmodified). Can be reduced to $O(n)$ by keeping only two adjacent rows.

---

## J. Key Learnings

- **Main DSA Concept:** Geometric Grid DP (same family as Maximal Square / Count Square Submatrices with All Ones).
- **Key Observation:** A height-`h` pyramid decomposes into its apex plus three overlapping height-`(h-1)` pyramids in the next row—so `min(left, mid, right) + 1` captures exact maximum height without scanning rows!
- **Common Mistakes:**
  - Adding `dp[i][j]` instead of `dp[i][j] - 1` (forgetting that 1-cell plots are invalid).
  - Skipping `dp[i + 1][j]` and only checking the two diagonal neighbors (which misses barren holes in the center column!).
  - Forgetting to reset `dp` between Pass 1 and Pass 2.
- **When to Reuse This Pattern:** Counting or maximizing axis-aligned shapes (squares, triangles, pyramids, diamonds) in binary matrices.
- **Similar Problems:**
  - [Count Square Submatrices with All Ones](https://leetcode.com/problems/count-square-submatrices-with-all-ones/) (Medium)
  - [Get Biggest Three Rhombus Sums in a Grid](https://leetcode.com/problems/get-biggest-three-rhombus-sums-in-a-grid/) (Medium)
