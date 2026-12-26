# 994. Rotting Oranges

## A. Problem Overview

- **Problem #:** 994
- **Title:** Rotting Oranges
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Breadth-First Search (Multi-source BFS), Matrix
- **LeetCode URL:** [https://leetcode.com/problems/rotting-oranges/](https://leetcode.com/problems/rotting-oranges/)
- **C++ Solution:** [0994-rotting-oranges.cpp](./0994-rotting-oranges.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

---

## B. Understand the Problem

- **What is given?**
  - An `m x n` grid where each cell holds:
    - `0` = empty cell
    - `1` = fresh orange
    - `2` = rotten orange
- **How does rotting spread?**
  - Every minute, **every** currently rotten orange simultaneously infects all adjacent fresh oranges (up, down, left, right — 4-directional, no diagonals).
- **What do we need to find?**
  - The minimum number of minutes until **no fresh oranges remain**.
- **Edge cases & expected output:**
  - If there are already `0` fresh oranges at minute `0`, return `0`.
  - If at least one fresh orange can never be reached, return `-1`.

---

## C. Examples

### Example 1
```text
Input: grid = [[2,1,1],[1,1,0],[0,1,1]]
Output: 4
```
**Explanation:** Starting from the single rotten orange at `(0, 0)`, rot spreads level by level: minute 1 rots `(1,0)` and `(0,1)`; minute 2 rots `(1,1)` and `(0,2)`; minute 3 rots `(2,1)`; minute 4 rots `(2,2)`. All 6 fresh oranges are rotten after 4 minutes.

### Example 2
```text
Input: grid = [[2,1,1],[0,1,1],[1,0,1]]
Output: -1
```
**Explanation:** The orange in the bottom left corner `(row 2, column 0)` is never rotten, because rotting only happens 4-directionally and it is blocked by empty cells `0` above and to its right.

### Example 3
```text
Input: grid = [[0,2]]
Output: 0
```
**Explanation:** Since there are already no fresh oranges at minute 0, the answer is just `0`.

### Constraints
- `m == grid.length`
- `n == grid[i].length`
- `1 <= m, n <= 10`
- `grid[i][j]` is `0`, `1`, or `2`.

---

## D. Brute Force Approach

1. Repeatedly scan the entire `m x n` grid each minute.
2. Mark fresh oranges adjacent to any rotten orange into a temporary copy of the grid (so newly rotten oranges don't spread again within the same minute).
3. Stop when a full minute produces no new rotten oranges.
4. If any `1` remains, return `-1`; otherwise return the elapsed minutes.

- **Time Complexity:** `O((m * n)^2)` in the worst case (a winding snake path takes `O(m * n)` minutes, each scanning `m * n` cells).
- **Space Complexity:** `O(m * n)` for the snapshot grid copy.
- **Why optimization is needed:** Re-scanning untouched empty and already-rotten cells every minute wastes work. We only ever need to process the **frontier** of newly rotten oranges.

---

## E. Optimized Approach

- **Main observation:** All initially rotten oranges spread rot **in parallel** — this is the exact textbook definition of **Multi-Source BFS** on an unweighted grid.
- **How to arrive at it:**
  - Think of every minute as one BFS layer (distance `1, 2, 3, ...` from the nearest initial rotten orange).
  - Instead of running a separate BFS from each `2`, push **all** initial `2`s into the queue before the loop starts.
- **Key details:**
  - Track `freshCount` upfront.
  - Early exit with `0` if `freshCount == 0`.
  - Loop condition `while (!q.empty() && freshCount)` stops immediately once the last fresh orange rots, avoiding an extra off-by-one `time++` on the final empty frontier.
  - Mark `grid[nr][nc] = 2` *when pushing into the queue* (not when popping) to prevent duplicate pushes.
- **Minor implementation note:** Marking `grid[nr][nc] = 2` mutates the input grid in-place rather than allocating a separate `visited` matrix.

---

## F. Step-by-Step Dry Run

Tracing **Example 1**: `grid = [[2,1,1],[1,1,0],[0,1,1]]`

Direction order in code: `dirs = {{1,0}, {-1,0}, {0,1}, {0,-1}}` (down, up, right, left).

- **Initial scan:** `q = [(0,0)]`, `freshCount = 6`, `time = 0`.

| Minute | Queue Start (`len`) | Popped Cell | Newly Rotten Cells Added | `freshCount` Left | `time` After |
| :---: | :---: | :---: | :--- | :---: | :---: |
| Init | `[(0,0)]` (`1`) | — | — | `6` | `0` |
| 1 | `[(0,0)]` (`1`) | `(0,0)` | `(1,0)`, `(0,1)` | `4` | `1` |
| 2 | `[(1,0), (0,1)]` (`2`) | `(1,0)` | `(1,1)` | `3` | — |
| 2 | *(same wave)* | `(0,1)` | `(0,2)` | `2` | `2` |
| 3 | `[(1,1), (0,2)]` (`2`) | `(1,1)` | `(2,1)` | `1` | — |
| 3 | *(same wave)* | `(0,2)` | *(none)* | `1` | `3` |
| 4 | `[(2,1)]` (`1`) | `(2,1)` | `(2,2)` | `0` | `4` |

After minute 4, `freshCount == 0`, so `while (!q.empty() && freshCount)` exits immediately without incrementing `time` for `(2,2)`. Returns **`4`**.

---

## G. Visual Explanation

```mermaid
flowchart LR
    T0["Min 0: (0,0)"] --> T1A["Min 1: (1,0)"]
    T0 --> T1B["Min 1: (0,1)"]
    T1A --> T2A["Min 2: (1,1)"]
    T1B --> T2A
    T1B --> T2B["Min 2: (0,2)"]
    T2A --> T3["Min 3: (2,1)"]
    T3 --> T4["Min 4: (2,2)"]
```

Each column represents one simultaneous BFS wave (one minute). Because `(1,1)` is marked rotten when `(1,0)` pushes it, `(0,1)` does not push it a second time.

[Open interactive visualization](./visualization.html)

---

## H. C++ Solution

```cpp
/*
 * Problem: 994. Rotting Oranges
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Multi-source BFS propagating rot minute by minute
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/rotting-oranges/
 */

class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        int time = 0, freshCount = 0;
        queue<pair<int, int>> q;
        for(int i=0; i<m; i++){
            for(int j=0; j<n; j++){
                if(grid[i][j] == 2){
                    q.push({i, j});
                }
                else if(grid[i][j] == 1){
                    freshCount++;
                }
            }
        }
        if(freshCount == 0){
            return 0;
        }

        vector<vector<int>> dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        while(!q.empty() && freshCount){
            int len = q.size();
            while(len--){
                int row = q.front().first;
                int col = q.front().second;
                q.pop();
                for(int i=0; i<4; i++){
                    int nr = row + dirs[i][0];
                    int nc = col + dirs[i][1];
                    if(nr<0 || nc<0 || nr>=m || nc>=n || grid[nr][nc] != 1){
                        continue;
                    }
                    freshCount--;
                    grid[nr][nc] = 2;
                    q.push({nr, nc});
                }
            }
            time++;
        }

        return freshCount == 0 ? time : -1;
    }
};
```

### Key Line Explanations
- Initial nested loop — Enqueues all rotten oranges (multiple BFS sources at minute `0`) and counts total fresh oranges.
- `if(freshCount == 0) return 0;` — Handles grids with no fresh oranges immediately.
- `while(!q.empty() && freshCount)` — Processes one minute per outer iteration and stops as soon as all fresh oranges are gone.
- `int len = q.size();` — Snapshots the current wave size so newly infected oranges wait until the *next* minute.
- `freshCount--; grid[nr][nc] = 2; q.push({nr, nc});` — Marks the neighbor rotten immediately upon enqueueing so no cell is added twice.
- `return freshCount == 0 ? time : -1;` — Detects isolated unreachable fresh oranges.

---

## I. Complexity Analysis

- **Time Complexity:** `O(m * n)`. The initial scan visits every cell once, and each cell is enqueued, popped, and checks at most 4 neighbors once during BFS.
- **Space Complexity:** `O(m * n)` in the worst case for the BFS queue (e.g., if almost all cells are initially rotten or form a huge frontier). Input `grid` is mutated in-place, so no extra `visited` matrix is allocated.

---

## J. Key Learnings

- **Main DSA concept:** Multi-source BFS on a 2D grid (level-order wave propagation).
- **Key observation:** Seeding the queue with *all* starting sources gives the exact shortest time from the nearest source in one linear pass.
- **Common mistakes:**
  - Incrementing `time` for the final empty wave (solved cleanly by `&& freshCount` in the `while` condition).
  - Marking cells as rotten on *pop* instead of *push*, causing duplicates and wrong queue sizes.
  - Forgetting the `freshCount == 0` case when no rotten oranges exist either (returns `0`, not `-1`!).
- **When to reuse this pattern:** "Simultaneous spreading" / "minimum time to reach all cells" / "distance to nearest target" in unweighted grids.
- **Similar problems:**
  - [Walls and Gates](https://leetcode.com/problems/walls-and-gates/) (Medium)
  - [Battleships in a Board](https://leetcode.com/problems/battleships-in-a-board/) (Medium)
  - [Detonate the Maximum Bombs](https://leetcode.com/problems/detonate-the-maximum-bombs/) (Medium)
  - [Escape the Spreading Fire](https://leetcode.com/problems/escape-the-spreading-fire/) (Hard)
