# 3970. Shortest Path With at Most K Consecutive Identical Characters

## A. Problem Overview

- **Problem:** 3970. Shortest Path With at Most K Consecutive Identical Characters
- **Difficulty:** Medium
- **Topics / Patterns:** Graph, Shortest Path, Heap (Priority Queue), Dijkstra
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/shortest-path-with-at-most-k-consecutive-identical-characters/](https://leetcode.com/problems/shortest-path-with-at-most-k-consecutive-identical-characters/)
- **Solution File:** [3970-shortest-path-with-at-most-k-consecutive-identical-characters.cpp](./3970-shortest-path-with-at-most-k-consecutive-identical-characters.cpp)

## B. Understand the Problem

You are given a directed weighted graph with `n` nodes (`0..n-1`), directed edges `[u, v, w]` (`w >= 1`), a label string `labels` assigning one lowercase letter to each node, and an integer `k`.

Find the **minimum total edge weight** from node `0` to node `n - 1` such that the string of node labels along your path never has **more than `k` identical characters in a row**. Return `-1` if no valid path exists. Revisiting nodes and edges is allowed.

## C. Examples

- **Example 1:** `n = 3, edges = [[0,1,1],[1,2,1],[0,2,3]], labels = "aab", k = 1` → **`3`**
  - Path `0 → 1 → 2` spells `"aab"` (2 `'a'`s in a row > `k = 1`, invalid). Direct edge `0 → 2` spells `"ab"` (cost `3`).
- **Example 2:** `n = 3, edges = [[0,1,1],[1,2,1],[0,2,3]], labels = "aab", k = 2` → **`2`**
  - Path `0 → 1 → 2` spells `"aab"` (allowed since `2 <= k`) with cost `1 + 1 = 2`.
- **Example 3:** `n = 3, edges = [[0,1,1],[1,2,1]], labels = "aaa", k = 2` → **`-1`**

## D. Brute Force Approach

Standard Dijkstra storing only `dist[u]` fails because a slightly longer path that ends with a **smaller streak** of identical letters might allow moving forward where the shorter path gets blocked.

## E. Optimized Approach

Run **State-Space Dijkstra** where each state is `(node, cnt)`:
- `node`: current vertex `u`.
- `cnt`: current length of the trailing consecutive identical labels ending at `u` (`1 <= cnt <= k`).

Algorithm:
1. Initialize `dist[n][k + 1]` with `INT_MAX`. Set `dist[0][1] = 0` and push `{0, 0, 1}` into a min-heap `{distance, node, cnt}`.
2. Pop `{d, u, cnt}`:
   - Skip stale entries where `d != dist[u][cnt]`.
   - Because all edge weights are positive, the first time we pop `u == n - 1`, `d` is guaranteed to be optimal — return `d` immediately!
3. For each outgoing edge `(v, w)` from `u`:
   - `nextCnt = (labels[u] == labels[v]) ? cnt + 1 : 1`.
   - If `nextCnt > k`, skip the transition.
   - If `d + w < dist[v][nextCnt]`, update and push `{d + w, v, nextCnt}`.
4. If the heap empties, return `-1`.

## F. Step-by-Step Dry Run

`n = 3, edges = [[0,1,1],[1,2,1],[0,2,3]], labels = "aab", k = 1`:

| Popped `(d, u, cnt)` | Outgoing edge `(v, w)` | `labels[u] vs labels[v]` | `nextCnt` | Action |
| :---: | :---: | :---: | :---: | :--- |
| `(0, 0, 1)` | `(1, 1)` | `'a' == 'a'` | `2 > 1` | Skip (violates `k`) |
| `(0, 0, 1)` | `(2, 3)` | `'a' != 'b'` | `1 <= 1` | Set `dist[2][1] = 3`, push `(3, 2, 1)` |
| `(3, 2, 1)` | — | Target `n - 1` reached! | — | Return **`3`** |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: dist[0][1] = 0, pq.push({0, 0, 1})"] --> B["Pop smallest (d, u, cnt)"]
    B --> C{"d != dist[u][cnt]?"}
    C -- Yes --> B
    C -- No --> D{"u == n - 1?"}
    D -- Yes --> E["Return d"]
    D -- No --> F["For each edge (u -> v, w): nextCnt = same label ? cnt + 1 : 1"]
    F --> G{"nextCnt <= k and d + w < dist[v][nextCnt]?"}
    G -- Yes --> H["Update dist[v][nextCnt] and push"]
    G -- No --> B
    H --> B
```

## H. C++ Solution

```cpp
class Solution {
public:
    int shortestPath(int n, vector<vector<int>>& edges, string labels, int k) {
        vector<vector<pair<int, int>>> adj(n);

        for (auto& e : edges) {
            adj[e[0]].push_back({e[1], e[2]});
        }

        vector<vector<int>> dist(n, vector<int>(k + 1, INT_MAX));

        priority_queue<
            tuple<int, int, int>,
            vector<tuple<int, int, int>>,
            greater<tuple<int, int, int>>
        > pq;

        dist[0][1] = 0;
        pq.push({0, 0, 1});

        while (!pq.empty()) {
            auto [d, u, cnt] = pq.top();
            pq.pop();

            if (d != dist[u][cnt]) continue;

            if (u == n - 1) return d;

            for (auto [v, w] : adj[u]) {
                int nextCnt = (labels[u] == labels[v]) ? cnt + 1 : 1;

                if (nextCnt > k) continue;

                int nd = d + w;

                if (nd < dist[v][nextCnt]) {
                    dist[v][nextCnt] = nd;
                    pq.push({nd, v, nextCnt});
                }
            }
        }

        return -1;
    }
};
```

- Starting with `cnt = 1` correctly counts the label of node `0` itself as a run of length 1.
- The early return `if (u == n - 1) return d;` works because `pq` pops states in non-decreasing distance order.

## I. Complexity Analysis

- **Time Complexity:** `O(E * k log(V * k))` — there are `V * k` states and each edge can be relaxed from up to `k` different run lengths.
- **Space Complexity:** `O(V * k + E)` — for `dist[n][k + 1]`, adjacency list `adj`, and heap `pq`.

## J. Key Learnings

- **Main Concept:** Expanding Dijkstra's state from `u` to `(u, extra_constraint)` solves shortest paths with path-dependent limits cleanly.
- **Common Mistake:** Starting `cnt` at `0` instead of `1`, or forgetting to track `cnt` in `dist` (which prematurely prunes valid longer paths with shorter runs).
- **When to Reuse:** Any shortest-path problem with a small state constraint (at most `k` stops, tickets, color streaks, or fuel).
