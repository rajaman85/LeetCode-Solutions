# 1584. Min Cost to Connect All Points

## A. Problem Overview

- **Problem #:** 1584
- **Title:** Min Cost to Connect All Points
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Union-Find, Graph Theory, Minimum Spanning Tree (Prim's Algorithm, Kruskal's Algorithm)
- **LeetCode URL:** [https://leetcode.com/problems/min-cost-to-connect-all-points/](https://leetcode.com/problems/min-cost-to-connect-all-points/)
- **C++ Solution:** [1584-min-cost-to-connect-all-points.cpp](./1584-min-cost-to-connect-all-points.cpp)

---

## B. Understand the Problem

- **What is given?**
  - `n` distinct points on a 2D plane: `points[i] = [xi, yi]`.
  - The cost of connecting two points `i` and `j` is their **Manhattan distance**: `|xi - xj| + |yi - yj|`.
- **What do we need to find?**
  - The **minimum total cost** to connect all points so that there is exactly one simple path between any pair of points — i.e., the total weight of a **Minimum Spanning Tree (MST)**.
- **Expected output:**
  - A single integer: the MST total cost.

---

## C. Examples

### Example 1
```text
Input: points = [[0,0],[2,2],[3,10],[5,2],[7,0]]
Output: 20
```
**Explanation:** Connecting `(0,0) - (2,2)` (cost `4`), `(2,2) - (5,2)` (cost `3`), `(5,2) - (7,0)` (cost `4`), and `(2,2) - (3,10)` (cost `9`) gives a total cost of `4 + 3 + 4 + 9 = 20`, with a unique path between every pair of points.

### Example 2
```text
Input: points = [[3,12],[-2,5],[-4,1]]
Output: 18
```
**Explanation:** Manhattan distances are:
- `d(0, 1) = |3 - (-2)| + |12 - 5| = 5 + 7 = 12`
- `d(1, 2) = |-2 - (-4)| + |5 - 1| = 2 + 4 = 6`
- `d(0, 2) = |3 - (-4)| + |12 - 1| = 7 + 11 = 18`
The MST picks edges `(0,1)` and `(1,2)` for cost `12 + 6 = 18`.

### Constraints
- `1 <= points.length <= 1000`
- `-10^(6) <= xi, yi <= 10^(6)`
- All pairs `(xi, yi)` are distinct.

---

## D. Brute Force Approach

1. Build all `n * (n - 1) / 2` possible edges.
2. Try every spanning tree subset of `n - 1` edges that connects all `n` vertices and track the minimum sum.

- **Time Complexity:** `n^(n - 2)` possible labeled spanning trees (Cayley's formula) — completely intractable even for `n = 15`.
- **Space Complexity:** `O(n^2)` to store pairwise edges.
- **Why optimization is needed:** MST has the **cut property**: the cheapest edge crossing any cut between visited and unvisited nodes is always safe to include. Greedy algorithms like Prim's and Kruskal's exploit this directly.

---

## E. Optimized Approach

- **Main observation:** The input defines a **complete weighted graph** on `n` vertices where edge weights are Manhattan distances. Using **Prim's algorithm**, start from vertex `0` and repeatedly attach the closest unvisited vertex to the growing MST.
- **Data structures in this implementation:**
  - `visited`: marks vertices already locked into the MST.
  - `dist`: stores the cheapest known edge connecting each unvisited vertex to the current MST (prunes worse pushes to the heap).
  - `pq`: min-heap of `{cost, vertex}` pairs.
- **Why it works (Prim's cut property):** When `{cost, u}` is popped and `u` is not yet visited, `cost` is guaranteed to be the smallest distance from `u` to the already-visited component. Adding `u` grows the MST optimally.
- **Textbook alternative (strictly better for dense/complete graphs!):** Because this graph has `O(n^2)` edges, **array-based Prim's** (scanning `dist` linearly in `O(n)` instead of using a heap) achieves **`O(n^2)` time and `O(n)` space**, avoiding the `log n` heap factor and `O(n^2)` heap memory! For `n <= 1000`, the min-heap version with `dist` pruning also runs comfortably fast.

---

## F. Step-by-Step Dry Run

Tracing **Example 1**: `0=(0,0), 1=(2,2), 2=(3,10), 3=(5,2), 4=(7,0)`

Initial: `dist = [0, INF, INF, INF, INF]`, `visited = [F, F, F, F, F]`, `pq = [(0,0)]`, `ans = 0`.

| Pop `(cost, u)` | Visit? | `ans` | Relaxations (`d < dist[v]`) | `dist` After |
| :---: | :---: | :---: | :--- | :--- |
| `(0, 0)` | Yes | `0` | `d(0,1)=4, d(0,2)=13, d(0,3)=7, d(0,4)=7` | `[0, 4, 13, 7, 7]` |
| `(4, 1)` | Yes | `4` | `d(1,2)=9 < 13`, `d(1,3)=3 < 7`; `d(1,4)=7` (skip) | `[0, 4, 9, 3, 7]` |
| `(3, 3)` | Yes | `7` | `d(3,2)=10` (skip), `d(3,4)=4 < 7` | `[0, 4, 9, 3, 4]` |
| `(4, 4)` | Yes | `11` | `d(4,2)=14` (skip) | `[0, 4, 9, 3, 4]` |
| `(7, 3)` | Skip (`visited`) | `11` | — | — |
| `(7, 4)` | Skip (`visited`) | `11` | — | — |
| `(9, 2)` | Yes | `20` | *(all other nodes visited)* | `[0, 4, 9, 3, 4]` |
| `(13, 2)` | Skip (`visited`) | `20` | — | — |

All 5 points connected. Returns **`20`**.

---

## G. Visual Explanation

```mermaid
graph LR
    P0["0: (0,0)"] ---|"4"| P1["1: (2,2)"]
    P1 ---|"3"| P3["3: (5,2)"]
    P3 ---|"4"| P4["4: (7,0)"]
    P1 ---|"9"| P2["2: (3,10)"]
```

Total MST weight = `4 + 3 + 4 + 9 = 20`. Note how Prim's algorithm ignores longer edges like `(0,3)=7` once a shorter bridge `(1,3)=3` becomes available after visiting point `1`.

---

## H. C++ Solution

```cpp
/*
 * Problem: 1584. Min Cost to Connect All Points
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Prim's MST algorithm using a min-heap over Manhattan distances
 * Time Complexity: O(n^2 log n)
 * Space Complexity: O(n^2)
 * Link: https://leetcode.com/problems/min-cost-to-connect-all-points/
 */

class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();

        vector<int> dist(n, INT_MAX);
        vector<bool> visited(n, false);

        priority_queue<pair<int, int>,
                       vector<pair<int, int>>,
                       greater<pair<int, int>>> pq;

        pq.push({0, 0});
        dist[0] = 0;

        int ans = 0;

        while (!pq.empty()) {
            auto [cost, u] = pq.top();
            pq.pop();

            if (visited[u])
                continue;

            visited[u] = true;
            ans += cost;

            for (int v = 0; v < n; v++) {
                if (!visited[v]) {
                    int d = abs(points[u][0] - points[v][0]) +
                            abs(points[u][1] - points[v][1]);

                    if (d < dist[v]) {
                        dist[v] = d;
                        pq.push({d, v});
                    }
                }
            }
        }

        return ans;
    }
};
```

### Key Line Explanations
- `priority_queue<pair<int, int>, ..., greater<pair<int, int>>> pq;` — Min-heap ordered by edge cost first (`{cost, node}`).
- `if (visited[u]) continue;` — Skips outdated heap entries for vertices already added to the MST.
- `visited[u] = true; ans += cost;` — Locks `u` into the MST and adds its minimum connecting edge cost.
- `if (d < dist[v])` — Only pushes `{d, v}` when it strictly improves the best known bridge to `v`, reducing unnecessary heap insertions.
- Notice we compute Manhattan distance on the fly instead of building an `n x n` adjacency matrix!

---

## I. Complexity Analysis

- **Time Complexity:** `O(n^2 log n)` worst case. There are up to `O(n^2)` edges considered across all vertices, and each heap push/pop takes `O(log(n^2)) = O(log n)`.
- **Space Complexity:** `O(n^2)` worst case for the min-heap `pq` (plus `O(n)` for `dist` and `visited`). *(Note: Linear-scan Prim's without a heap reduces this to `O(n^2)` time and `O(n)` space on complete graphs.)*

---

## J. Key Learnings

- **Main DSA concept:** Minimum Spanning Tree (Prim's algorithm).
- **Key observation:** Computing edge weights lazily on the fly avoids storing all `n^2` edges explicitly.
- **Common mistakes:**
  - Confusing Prim's update (`d < dist[v]`) with Dijkstra's update (`cost + d < dist[v]`). MST cares about the single **edge weight** joining `v` to the tree, not total path distance from node `0`!
  - Forgetting `if (visited[u]) continue;`, which double-counts vertices via stale heap entries.
  - Pre-computing a huge edge list for Kruskal's when `O(n)`-space Prim's is cleaner on dense graphs.
- **When to reuse this pattern:** Connecting all nodes/islands/cities at minimum total wiring or edge cost (especially when the graph is dense or implicit).
- **Similar problems:**
  - [Minimum Number of Lines to Cover Points](https://leetcode.com/problems/minimum-number-of-lines-to-cover-points/) (Medium)
  - Connecting Cities With Minimum Cost (1135)
