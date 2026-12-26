# 200. Number of Islands

## A. Problem Overview

- **Problem #:** 200
- **Title:** Number of Islands
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Depth-First Search (DFS), Breadth-First Search (BFS), Union-Find, Matrix, Connected Components
- **LeetCode URL:** [https://leetcode.com/problems/number-of-islands/](https://leetcode.com/problems/number-of-islands/)
- **C++ Solution:** [0200-number-of-islands.cpp](./0200-number-of-islands.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

## B. Understand the Problem

- **What is given?**
  - An `m x n` 2D grid of characters where `'1'` represents **land** and `'0'` represents **water**.
- **What do we need to find?**
  - The total number of **islands** in the grid.
- **Conditions:**
  - Two land cells belong to the same island if they are connected **horizontally or vertically** (4-directionally — diagonals do NOT count).
  - All four edges outside the grid are surrounded by water.
- **Expected output:**
  - An integer count of distinct connected components of `'1'`s.

## C. Examples

### Example 1

```
Input: grid = [
  ["1","1","1","1","0"],
  ["1","1","0","1","0"],
  ["1","1","0","0","0"],
  ["0","0","0","0","0"]
]
Output: 1
```

All `'1'` cells are connected horizontally or vertically as a single landmass, so there is `1` island.

### Example 2

```
Input: grid = [
  ["1","1","0","0","0"],
  ["1","1","0","0","0"],
  ["0","0","1","0","0"],
  ["0","0","0","1","1"]
]
Output: 3
```

Because diagonal cells do not connect:
- Island 1: top-left `2x2` block `{(0,0),(0,1),(1,0),(1,1)}`
- Island 2: center cell `{(2,2)}`
- Island 3: bottom-right pair `{(3,3),(3,4)}`

### Constraints

- `m == grid.length`
- `n == grid[i].length`
- `1 <= m, n <= 300`
- `grid[i][j]` is `'0'` or `'1'`.

## D. Brute Force Approach

If you tried scanning every land cell and re-checking all reachable cells from scratch without marking visited cells, you would repeatedly rediscover the same island — and in fact loop forever between adjacent `'1'` cells. Checking every pair of land cells for reachability using uncached BFS/DFS would take `O((m * n)^2)` time. Since every cell only needs to be visited **once** as part of its island, tracking visited cells immediately brings the solution down to linear `O(m * n)` time.

## E. Optimized Approach

- **Main observation:** This problem is literally **counting connected components** in an implicit 4-directional grid graph.
- **In-place "sinking" trick:** Whenever the outer scan encounters an unvisited land cell `'1'`:
  1. Increment `count` (we discovered a brand-new island!).
  2. Launch **DFS** from `(i, j)` to visit every cell in that island and flip it from `'1'` to `'0'` ("sink" it).
  3. Because the entire island is now `'0'`, the outer loop will never count it again!
- **Data structures:**
  - The input `grid` itself serves as the visited set (saving `O(m * n)` explicit boolean matrix memory).
  - Recursion call stack for DFS.
- **Beginner intuition:** Imagine flying over an archipelago. Each time you spot an unmapped piece of land, mark `+1` on your island counter and immediately erase that entire connected island from the map so you never accidentally count it a second time.
- **Alternative approaches:**
  - **BFS** with a queue avoids deep recursion stack overflow on huge grids.
  - **Union-Find (DSU)** works great if land cells are added dynamically (as in *Number of Islands II*).
  - If the caller requires `grid` to remain **unmodified**, maintain a separate `visited[m][n]` array instead of overwriting `'1'` with `'0'`.

## F. Step-by-Step Dry Run

Tracing **Example 2**:
```
Row 0: 1 1 0 0 0
Row 1: 1 1 0 0 0
Row 2: 0 0 1 0 0
Row 3: 0 0 0 1 1
```

| Outer scan `(i, j)` | `grid[i][j]` | Action | Cells sunk by DFS | `count` |
| :---: | :---: | :--- | :--- | :---: |
| `(0, 0)` | `'1'` | New island! Increment & DFS | `(0,0) -> (1,0) -> (1,1) -> (0,1)` | `1` |
| `(0, 1)..(2, 1)` | `'0'` | Already water or sunk; skip | — | `1` |
| `(2, 2)` | `'1'` | New island! Increment & DFS | `(2,2)` (all 4 neighbors are `'0'`) | `2` |
| `(2, 3)..(3, 2)` | `'0'` | Water; skip | — | `2` |
| `(3, 3)` | `'1'` | New island! Increment & DFS | `(3,3) -> (3,4)` | `3` |
| `(3, 4)` | `'0'` | Already sunk; skip | — | `3` |

Notice the DFS order inside Island 1 follows the code's exact direction order: down `(i+1,j)`, up `(i-1,j)`, right `(i,j+1)`, left `(i,j-1)`.
Starting at `(0,0)`: marks `(0,0)` -> goes down to `(1,0)` -> down `(2,0)` returns -> up `(0,0)` returns -> right `(1,1)` -> down `(2,1)` returns -> up `(0,1)` -> all 4 neighbors of `(0,1)` return!

**Final Output:** `3`

## G. Visual Explanation

```mermaid
flowchart TD
    S["Scan cell (i, j)"] --> C{"Is grid[i][j] == '1'?"}
    C -- "No (water or sunk)" --> NEXT["Move to next cell"]
    C -- "Yes (new island)" --> INC["count++"]
    INC --> DFS["dfs(i, j): sink cell to '0'"]
    DFS --> D1["Down (i+1, j)"]
    DFS --> D2["Up (i-1, j)"]
    DFS --> D3["Right (i, j+1)"]
    DFS --> D4["Left (i, j-1)"]
    D1 --> NEXT
    D2 --> NEXT
    D3 --> NEXT
    D4 --> NEXT
```

Each `'1'` discovered by the double loop triggers a single flood-fill DFS that sinks the whole connected landmass before the scan continues.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 200. Number of Islands
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Grid DFS sinking visited land cells to 0
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/number-of-islands/
 */

class Solution {
public:
    void dfs(vector<vector<char>>& grid, int i, int j) {
        int m = grid.size();
        int n = grid[0].size();

        if (i < 0 || j < 0 || i >= m || j >= n || grid[i][j] == '0')
            return;

        grid[i][j] = '0';

        dfs(grid, i + 1, j);
        dfs(grid, i - 1, j);
        dfs(grid, i, j + 1);
        dfs(grid, i, j - 1);
    }

    int numIslands(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int count = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '1') {
                    count++;
                    dfs(grid, i, j);
                }
            }
        }

        return count;
    }
};
```

### Code Breakdown

- **Base case:** Stops immediately if `(i, j)` goes out of bounds or hits water (`'0'`). Note `'0'` also catches already-visited land!
- **Mark before recursing:** `grid[i][j] = '0';` prevents neighboring cells from recursing back to `(i, j)` infinitely.
- **4-directional recursion:** Calls `dfs` down, up, right, and left (no diagonals).
- **Outer loop:** Visits every cell once; only unvisited land starts a new DFS and increments `count`.
- **Caveats:** Mutates `grid` in-place (use a separate `visited` matrix if the original grid must be preserved). Also assumes `grid` is non-empty (guaranteed by `1 <= m, n <= 300`).

## I. Complexity Analysis

Let `m` be the number of rows and `n` be the number of columns.

- **Time Complexity:** `O(m * n)`.
  - *Why:* The outer loop inspects every cell once, and each land cell is flipped from `'1'` to `'0'` **at most once**, triggering at most 4 neighbor checks.
- **Space Complexity:** `O(m * n)`.
  - *Why:* No extra `visited` array is allocated, but in the worst case (an entire grid filled with `'1'`s or a winding snake), the DFS call stack can grow up to `m * n` frames deep.

## J. Key Learnings

- **Main DSA concept:** **Grid Flood Fill / Connected Components** via DFS.
- **Key observation:** Overwriting visited `'1'` cells to `'0'` eliminates a separate `visited` matrix when in-place mutation is allowed.
- **Common mistakes:**
  - Accidentally exploring diagonals (the problem specifies horizontal/vertical only).
  - Comparing against integer `1`/`0` instead of character literals `'1'`/`'0'`.
  - Forgetting boundary checks before reading `grid[i][j]`.
- **When to reuse this pattern:** Counting clusters, regions, lakes, or connected zones in any 2D matrix.
- **Similar problems:**
  - [Surrounded Regions](https://leetcode.com/problems/surrounded-regions/) (Medium)
  - [Walls and Gates](https://leetcode.com/problems/walls-and-gates/) (Medium)
  - [Number of Islands II](https://leetcode.com/problems/number-of-islands-ii/) (Hard)
  - [Number of Connected Components in an Undirected Graph](https://leetcode.com/problems/number-of-connected-components-in-an-undirected-graph/) (Medium)
