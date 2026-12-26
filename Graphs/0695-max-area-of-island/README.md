# 695. Max Area of Island

## A. Problem Overview

- **Problem #:** 695
- **Title:** Max Area of Island
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Depth-First Search (DFS), Breadth-First Search (BFS), Union-Find, Matrix, Connected Components
- **LeetCode URL:** [https://leetcode.com/problems/max-area-of-island/](https://leetcode.com/problems/max-area-of-island/)
- **C++ Solution:** [0695-max-area-of-island.cpp](./0695-max-area-of-island.cpp)

## B. Understand the Problem

- **What is given?**
  - An `m x n` binary matrix `grid` of integers where `1` represents land and `0` represents water.
- **What do we need to find?**
  - The **maximum area** (number of `1` cells) among all islands in the grid.
- **Conditions:**
  - Islands are connected **4-directionally** (up, down, left, right — diagonals do NOT connect islands).
  - All four boundaries outside the grid are surrounded by water.
  - If there are no islands (all `0`s), return `0`.
- **Expected output:**
  - An integer giving the size of the largest connected component of `1`s.

## C. Examples

### Example 1

```
Input: grid = [[0,0,1,0,0,0,0,1,0,0,0,0,0],[0,0,0,0,0,0,0,1,1,1,0,0,0],[0,1,1,0,1,0,0,0,0,0,0,0,0],[0,1,0,0,1,1,0,0,1,0,1,0,0],[0,1,0,0,1,1,0,0,1,1,1,0,0],[0,0,0,0,0,0,0,0,0,0,1,0,0],[0,0,0,0,0,0,0,1,1,1,0,0,0],[0,0,0,0,0,0,0,1,1,0,0,0,0]]
Output: 6
Explanation: The answer is not 11, because the island must be connected 4-directionally.
```

The cluster of 6 cells at rows `3..5`, cols `8..10` only touches the cluster of 5 cells at rows `6..7`, cols `7..9` diagonally between `(5,10)` and `(6,9)`, so they are separate islands (`6` and `5`), making `6` the max area.

### Example 2

```
Input: grid = [[0,0,0,0,0,0,0,0]]
Output: 0
```

No `1` exists anywhere in the grid, so `ans` stays `0`.

### Constraints

- `m == grid.length`
- `n == grid[i].length`
- `1 <= m, n <= 50`
- `grid[i][j]` is either `0` or `1`.

## D. Brute Force Approach

Just like *Number of Islands (200)*, running an uncached traversal from every `1` cell without marking visited cells causes either infinite cycles or `O((m * n)^2)` repeated traversals of the same islands. Tracking visited cells (here, by sinking `1 -> 0` in-place) guarantees each cell is counted once in `O(m * n)` total time.

## E. Optimized Approach

- **Main observation:** Identical connected-components flood fill to *Number of Islands (200)*, except instead of returning `void` and incrementing a counter by `1`, `dfs(grid, i, j)` **returns the total area** of the island it sinks!
- **Recursive formula:**
  - Out of bounds or water (`0`) -> return `0`.
  - Otherwise, sink `grid[i][j] = 0`, count `1` for this cell, and add the areas returned by its 4 neighbors:
    `area = 1 + dfs(down) + dfs(up) + dfs(right) + dfs(left)`.
- **Data structures:** Input `grid` mutated in-place as the visited marker, plus DFS call stack.
- **Beginner intuition:** Each land cell says: "I count for `1` square, plus whatever my 4 unvisited neighbors count for." Because we immediately sink each cell to `0` upon arrival, no cell is ever double-counted.
- **Alternative approaches:** Iterative BFS/DFS with a queue/stack avoids deep recursion stack growth; use a separate `visited` matrix if the original `grid` must not be modified.

## F. Step-by-Step Dry Run

Input (**Example 1** — `8 x 13` matrix, showing each island discovered in row-major order):

```
Row 0: 0 0 1 0 0 0 0 1 0 0 0 0 0
Row 1: 0 0 0 0 0 0 0 1 1 1 0 0 0
Row 2: 0 1 1 0 1 0 0 0 0 0 0 0 0
Row 3: 0 1 0 0 1 1 0 0 1 0 1 0 0
Row 4: 0 1 0 0 1 1 0 0 1 1 1 0 0
Row 5: 0 0 0 0 0 0 0 0 0 0 1 0 0
Row 6: 0 0 0 0 0 0 0 1 1 1 0 0 0
Row 7: 0 0 0 0 0 0 0 1 1 0 0 0 0
```

| Discovery Order | First cell `(i, j)` | Cells belonging to island (sunk to `0`) | Returned `area` | `ans = max(ans, area)` |
| :---: | :---: | :--- | :---: | :---: |
| 1 | `(0, 2)` | `(0,2)` | `1` | `1` |
| 2 | `(0, 7)` | `(0,7), (1,7), (1,8), (1,9)` | `4` | `4` |
| 3 | `(2, 1)` | `(2,1), (3,1), (4,1), (2,2)` | `4` | `4` |
| 4 | `(2, 4)` | `(2,4), (3,4), (4,4), (4,5), (3,5)` | `5` | `5` |
| 5 | `(3, 8)` | `(3,8), (4,8), (4,9), (4,10), (5,10), (3,10)` | `6` | **`6`** |
| 6 | `(6, 7)` | `(6,7), (7,7), (7,8), (6,8), (6,9)` | `5` | `6` |

All remaining cells are `0` (original water or already sunk). Total land cells accounted for: `1 + 4 + 4 + 5 + 6 + 5 = 25`.

**Final Output:** `6`

## G. Visual Explanation

```mermaid
flowchart TD
    START["dfs(i, j)"] --> CHK{"Out of bounds or grid[i][j] == 0?"}
    CHK -- "Yes" --> RET0["return 0"]
    CHK -- "No" --> SINK["grid[i][j] = 0, area = 1"]
    SINK --> N1["+ dfs(i+1, j)"]
    SINK --> N2["+ dfs(i-1, j)"]
    SINK --> N3["+ dfs(i, j+1)"]
    SINK --> N4["+ dfs(i, j-1)"]
    N1 --> RET["return area"]
    N2 --> RET
    N3 --> RET
    N4 --> RET
```

Every `1` cell encountered by the outer loop initiates one DFS tree that sums the size of its entire connected component and sinks every cell in it to `0`.

## H. C++ Solution

```cpp
/*
 * Problem: 695. Max Area of Island
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Grid DFS summing connected island cell areas
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/max-area-of-island/
 */

class Solution {
public:
    int dfs(vector<vector<int>>& grid, int i, int j) {
        int m = grid.size();
        int n = grid[0].size();

        if (i < 0 || j < 0 || i >= m || j >= n || grid[i][j] == 0)
            return 0;

        grid[i][j] = 0;

        int area = 1;

        area += dfs(grid, i + 1, j);
        area += dfs(grid, i - 1, j);
        area += dfs(grid, i, j + 1);
        area += dfs(grid, i, j - 1);

        return area;
    }

    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int ans = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    ans = max(ans, dfs(grid, i, j));
                }
            }
        }

        return ans;
    }
};
```

### Code Breakdown

- **Base case:** Returns `0` for out-of-bounds indices or water/already-sunk cells (`0`).
- **Sink before recursing:** `grid[i][j] = 0;` guarantees each cell contributes `1` to `area` exactly once.
- **Accumulation:** Starts `area = 1` for the current cell, then adds the returned areas from down, up, right, and left.
- **Global maximum:** Outer loop tracks `ans = max(ans, dfs(grid, i, j))` initialized to `0` (so an all-water grid returns `0`).
- **Caveats:** Mutates `grid` in-place (pass a `visited` matrix if caller needs original values) and assumes non-empty grid (`1 <= m, n <= 50`).

## I. Complexity Analysis

Let `m` be the number of rows and `n` be the number of columns.

- **Time Complexity:** `O(m * n)`.
  - *Why:* Every cell is scanned once in the outer loop and sunk/visited at most once by `dfs`, performing `O(1)` work (4 recursive calls) per land cell.
- **Space Complexity:** `O(m * n)`.
  - *Why:* In the worst case where the entire grid is one connected island of `1`s, the recursion call stack reaches depth `m * n`.

## J. Key Learnings

- **Main DSA concept:** **Measuring connected-component size** in a 2D grid via DFS.
- **Key observation:** Returning a subtree/component aggregate (`int`) from DFS cleanly computes island area without global mutable counters.
- **Common mistakes:**
  - Checking `'1'`/`'0'` characters instead of integers `1`/`0` (unlike *Number of Islands*, this grid holds `int`).
  - Accidentally including diagonal neighbors.
  - Using a shared global counter and forgetting to reset it between islands (returning `area` directly avoids this bug completely!).
- **When to reuse this pattern:** Largest connected cluster, biggest component size, flood-fill area measurement.
- **Similar problems:**
  - [Number of Islands](https://leetcode.com/problems/number-of-islands/) (Medium)
  - [Battleships in a Board](https://leetcode.com/problems/battleships-in-a-board/) (Medium)
  - [Island Perimeter](https://leetcode.com/problems/island-perimeter/) (Easy)
  - [Largest Submatrix With Rearrangements](https://leetcode.com/problems/largest-submatrix-with-rearrangements/) (Medium)
