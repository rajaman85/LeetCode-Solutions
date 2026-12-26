# 1631. Path With Minimum Effort

## A. Problem Overview

- **Problem #:** 1631
- **Title:** Path With Minimum Effort
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Binary Search, Depth-First Search, Breadth-First Search, Union-Find, Heap (Priority Queue), Matrix, Dijkstra's Algorithm
- **LeetCode URL:** [https://leetcode.com/problems/path-with-minimum-effort/](https://leetcode.com/problems/path-with-minimum-effort/)
- **C++ Solution:** [1631-path-with-minimum-effort.cpp](./1631-path-with-minimum-effort.cpp)

---

## B. Understand the Problem

- **What is given?**
  - A 2D grid `heights` of size `rows x columns`, where `heights[row][col]` is the elevation of cell `(row, col)`.
  - You start at `(0, 0)` and want to reach `(rows - 1, columns - 1)`, moving 4-directionally (up, down, left, right).
- **How is a route's effort measured?**
  - A route's effort is the **maximum** absolute height difference `|heights[a] - heights[b]|` between any two consecutive cells along the route — **NOT** the sum of differences!
- **What do we need to find?**
  - The minimum possible effort among all routes from top-left to bottom-right.
- **Expected output:**
  - A single integer: the minimum effort required.

---

## C. Examples

### Example 1
```text
Input: heights = [[1,2,2],[3,8,2],[5,3,5]]
Output: 2
```
**Explanation:** The route `[1, 3, 5, 3, 5]` has consecutive differences `2, 2, 2, 2`, so its maximum absolute difference is `2`. This is better than `[1, 2, 2, 2, 5]`, whose maximum difference is `3`.

### Example 2
```text
Input: heights = [[1,2,3],[3,8,4],[5,3,5]]
Output: 1
```
**Explanation:** The route `[1, 2, 3, 4, 5]` has a maximum absolute difference of `1` in consecutive cells, which beats `[1, 3, 5, 3, 5]` (`2`).

### Example 3
```text
Input: heights = [[1,2,1,1,1],[1,2,1,2,1],[1,2,1,2,1],[1,2,1,2,1],[1,1,1,2,1]]
Output: 0
```
**Explanation:** Following the connected path of `1`s requires zero height change (`0` effort).

### Constraints
- `rows == heights.length`
- `columns == heights[i].length`
- `1 <= rows, columns <= 100`
- `1 <= heights[i][j] <= 10^(6)`

---

## D. Brute Force Approach

1. Run DFS/backtracking from `(0, 0)` exploring every simple path to `(m - 1, n - 1)`.
2. Maintain `currMax = max(currMax, |heights[r][c] - heights[nr][nc]|)` along each path.
3. Return the minimum `currMax` among all valid paths.

- **Time Complexity:** Exponential (`O(4^(m*n))` worst case without pruning).
- **Space Complexity:** `O(m * n)` recursion stack and visited matrix.
- **Why optimization is needed:** Even on a `10 x 10` grid, the number of simple paths is enormous.

---

## E. Optimized Approach

- **Main observation:** Minimize-the-maximum path cost behaves **monotonically**, just like shortest-path sum with non-negative weights: adding another step can only keep `max` the same or make it larger! That means **Dijkstra's algorithm** works directly if we replace `+` with `max`:
  ```text
  newEffort = max(effort, abs(heights[x][y] - heights[nx][ny]))
  ```
- **Data structures:**
  - `dist[m][n]` initialized to `INT_MAX` (`dist[0][0] = 0`): best known minimum effort to reach each cell.
  - Min-heap `pq` holding `{effort, x, y}` sorted by smallest `effort` first.
- **Why early return works:** Because edge costs are non-negative, the very first time `(m - 1, n - 1)` is popped from the min-heap, its `effort` is guaranteed to be globally optimal.
- **Alternative textbook approaches:**
  - **Binary Search + BFS/DFS:** Guess max allowed effort `mid` in `[0, 10^6]` and check reachability (`O(m*n log(maxH))`).
  - **Kruskal's / Union-Find:** Sort adjacent cell edges by weight and union until `(0,0)` connects to `(m-1,n-1)`.
- **Minor performance note:** This implementation uses `priority_queue<vector<int>, ...>`, which heap-allocates each 3-element vector. Using `tuple<int, int, int>` or a small struct keeps the same asymptotic complexity with lower constant overhead.

---

## F. Step-by-Step Dry Run

Tracing **Example 1**: `heights = [[1,2,2],[3,8,2],[5,3,5]]` (`m = 3, n = 3`)

Directions: right, left, down, up. Initial: `dist[0][0] = 0`, `pq = [(0,0,0)]`.

| Pop `(eff, x, y)` | Neighbor Relaxations (`newEff < dist[nx][ny]`) | Updated `dist` |
| :---: | :--- | :--- |
| `(0, 0, 0)` | `(0,1)`: `max(0,1)=1`; `(1,0)`: `max(0,2)=2` | `dist[0][1]=1, dist[1][0]=2` |
| `(1, 0, 1)` | `(0,2)`: `max(1,0)=1`; `(1,1)`: `max(1,6)=6` | `dist[0][2]=1, dist[1][1]=6` |
| `(1, 0, 2)` | `(1,2)`: `max(1,0)=1` | `dist[1][2]=1` |
| `(1, 1, 2)` | `(2,2)`: `max(1,3)=3` | `dist[2][2]=3` |
| `(2, 1, 0)` | `(1,1)`: `max(2,5)=5 < 6`; `(2,0)`: `max(2,2)=2` | `dist[1][1]=5, dist[2][0]=2` |
| `(2, 2, 0)` | `(2,1)`: `max(2,2)=2` | `dist[2][1]=2` |
| `(2, 2, 1)` | `(2,2)`: `max(2,2)=2 < 3` | `dist[2][2]=2` |
| **`(2, 2, 2)`** | **Target `(2, 2)` reached!** | **Returns `2`** |

Notice that `(3, 2, 2)` stays sitting in the heap and is never popped because the better `(2, 2, 2)` path pops first!

---

## G. Visual Explanation

```mermaid
flowchart LR
    A["(0,0): h=1"] -->|"diff = 2"| B["(1,0): h=3"]
    B -->|"diff = 2"| C["(2,0): h=5"]
    C -->|"diff = 2"| D["(2,1): h=3"]
    D -->|"diff = 2"| E["(2,2): h=5"]
    A -->|"diff = 1"| F["(0,1): h=2"]
    F -->|"diff = 0"| G["(0,2): h=2"]
    G -->|"diff = 0"| H["(1,2): h=2"]
    H -->|"diff = 3 (worse)"| E
```

The top-right path looks cheap initially (`1 -> 0 -> 0`), so Dijkstra explores it first — then stalls at the final step (`diff = 3`). That allows the `effort = 2` path along the bottom-left to pop first and win!

---

## H. C++ Solution

```cpp
/*
 * Problem: 1631. Path With Minimum Effort
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Modified Dijkstra minimizing maximum edge height difference
 * Time Complexity: O(m * n * log(m * n))
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/path-with-minimum-effort/
 */

class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int m = heights.size();
        int n = heights[0].size();

        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));

        priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;

        pq.push({0, 0, 0});
        dist[0][0] = 0;

        int dx[] = {0, 0, 1, -1};
        int dy[] = {1, -1, 0, 0};

        while (!pq.empty()) {
            auto curr = pq.top();
            pq.pop();

            int effort = curr[0];
            int x = curr[1];
            int y = curr[2];

            if (x == m - 1 && y == n - 1)
                return effort;

            if (effort > dist[x][y])
                continue;

            for (int k = 0; k < 4; k++) {
                int nx = x + dx[k];
                int ny = y + dy[k];

                if (nx >= 0 && ny >= 0 && nx < m && ny < n) {
                    int newEffort = max(effort, abs(heights[x][y] - heights[nx][ny]));

                    if (newEffort < dist[nx][ny]) {
                        dist[nx][ny] = newEffort;
                        pq.push({newEffort, nx, ny});
                    }
                }
            }
        }

        return 0;
    }
};
```

### Key Line Explanations
- `priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;` — Pops the cell with the smallest bottleneck effort so far (`curr[0]`).
- `if (x == m - 1 && y == n - 1) return effort;` — Safe early return because Dijkstra expands cells in non-decreasing effort order (also handles `1 x 1` grids returning `0`).
- `if (effort > dist[x][y]) continue;` — Skips stale entries that were superseded by a better path.
- `int newEffort = max(effort, abs(heights[x][y] - heights[nx][ny]));` — The bottleneck relaxation formula that turns classic Dijkstra into Minimax Dijkstra.

---

## I. Complexity Analysis

- **Time Complexity:** `O(m * n * log(m * n))`. There are `V = m * n` cells and `E <= 4 * m * n` edges; each relaxation pushes into the min-heap in `O(log(m * n))`.
- **Space Complexity:** `O(m * n)` for the `dist` matrix and the priority queue.

---

## J. Key Learnings

- **Main DSA concept:** Modified (Minimax) Dijkstra's algorithm on a weighted grid.
- **Key observation:** Any monotonic path-aggregation operator (like `max` instead of `+`) works with Dijkstra as long as extending a path never decreases its cost.
- **Common mistakes:**
  - Summing absolute height differences instead of taking `max(...)`.
  - Returning as soon as `(m - 1, n - 1)` is *pushed* instead of when it is *popped* (you'd miss a smaller effort path like `2` beating `3` in Example 1!).
  - Forgetting `if (effort > dist[x][y]) continue;`, leading to redundant neighbor expansions.
- **When to reuse this pattern:** "Minimize the maximum edge weight" or "maximize the minimum edge weight" path queries in grids or graphs.
- **Similar problems:**
  - [Swim in Rising Water](https://leetcode.com/problems/swim-in-rising-water/) (Hard)
  - [Path With Maximum Minimum Value](https://leetcode.com/problems/path-with-maximum-minimum-value/) (Medium)
  - [Find the Safest Path in a Grid](https://leetcode.com/problems/find-the-safest-path-in-a-grid/) (Medium)
