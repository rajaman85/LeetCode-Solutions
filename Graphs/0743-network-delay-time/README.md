# 743. Network Delay Time

## A. Problem Overview

- **Problem #:** 743
- **Title:** Network Delay Time
- **Difficulty:** Medium
- **Topics & Patterns:** Depth-First Search (DFS), Breadth-First Search (BFS), Graph Theory, Heap (Priority Queue), Shortest Path, Dijkstra's Algorithm
- **LeetCode URL:** [https://leetcode.com/problems/network-delay-time/](https://leetcode.com/problems/network-delay-time/)
- **C++ Solution:** [0743-network-delay-time.cpp](./0743-network-delay-time.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

## B. Understand the Problem

- **What is given?**
  - A directed, weighted network of `n` nodes labeled `1` to `n`.
  - A list `times` of edges `(ui, vi, wi)` meaning a signal takes `wi` time units (`wi >= 0`) to travel from `ui` to `vi`.
  - A starting node `k`.
- **What do we need to find?**
  - The **minimum time** for **all** `n` nodes to receive the signal sent simultaneously from `k`.
- **Conditions:**
  - Signal travels along **directed** edges only (from `ui` to `vi`).
  - If any node cannot be reached from `k`, return `-1`.
  - All edge weights are non-negative (`0 <= wi <= 100`).
- **Expected output:**
  - The maximum of the shortest arrival times across nodes `1..n`, or `-1` if any node has distance `∞`.

## C. Examples

### Example 1

```
Input: times = [[2,1,1],[2,3,1],[3,4,1]], n = 4, k = 2
Output: 2
```

From node `2`:
- Node `2` gets the signal at time `0`.
- Nodes `1` and `3` get the signal at time `1`.
- Node `4` gets the signal from `3` at time `1 + 1 = 2`.
All nodes have received it by time `max(1, 0, 1, 2) = 2`.

### Example 2

```
Input: times = [[1,2,1]], n = 2, k = 1
Output: 1
```

Directed edge `1 -> 2` with weight `1`. Node `1` at time `0`, node `2` at time `1`. Answer = `1`.

### Example 3

```
Input: times = [[1,2,1]], n = 2, k = 2
Output: -1
```

There is no outgoing edge from `2`, so node `1` never receives the signal. Answer = `-1`.

### Constraints

- `1 <= k <= n <= 100`
- `1 <= times.length <= 6000`
- `times[i].length == 3`
- `1 <= ui, vi <= n`
- `ui != vi`
- `0 <= wi <= 100`
- All the pairs `(ui, vi)` are unique. (i.e., no multiple edges.)

## D. Brute Force Approach

1. **DFS without priority ordering:** Explore paths from `k`, re-visiting nodes whenever a shorter path arrives. Without pruning/greedy settling order, a node can be relaxed many times across exponential paths.
2. **Bellman-Ford:** Relax every edge up to `n - 1` times in `O(V * E)` time. That works cleanly for negative weights too, and passes within constraints (`100 * 6000 = 6e5`), but is slower than Dijkstra when all weights are non-negative.

## E. Optimized Approach

- **Main observation:** Because the signal travels simultaneously along all outgoing edges, the time a node first hears the signal is simply the **shortest path distance** from `k` to that node. The network finishes receiving the signal at `max(dist[1..n])`.
- **Why Dijkstra's Algorithm fits perfectly:** All edge weights are non-negative (`wi >= 0`), so Dijkstra's greedy strategy using a **min-heap** finds exact single-source shortest paths efficiently!
- **Step-by-step logic:**
  1. Build adjacency list `adj[u] = [(v, w), ...]`.
  2. Initialize `dist[1..n] = INT_MAX`, set `dist[k] = 0`, push `{0, k}` to min-heap `pq`.
  3. While `pq` is non-empty:
     - Pop `{d, node}` with the smallest tentative distance.
     - **Lazy deletion:** If `d > dist[node]`, this entry is stale (a shorter path was already processed) -> `continue`.
     - For each edge `(next, weight)` from `node`: if `d + weight < dist[next]`, update `dist[next] = d + weight` and push `{dist[next], next}` to `pq`.
  4. Scan `i = 1..n`: if any `dist[i] == INT_MAX`, return `-1`; otherwise return `max(dist[i])`.
- **Data structures:**
  - `vector<vector<pair<int, int>>> adj(n + 1)`.
  - `vector<int> dist(n + 1, INT_MAX)`.
  - Min-heap `priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq`.
- **Beginner intuition:** Imagine water rippling outward through pipes of different lengths from node `k`. The min-heap always jumps to the **earliest arrival** next, permanently locking in that node's shortest time before expanding its neighbors.

## F. Step-by-Step Dry Run

Input (**Example 1**): `times = [[2,1,1],[2,3,1],[3,4,1]]`, `n = 4`, `k = 2`.

Adjacency list: `adj[1] = []`, `adj[2] = [(1,1), (3,1)]`, `adj[3] = [(4,1)]`, `adj[4] = []`.
Initial: `dist[1..4] = [INF, 0, INF, INF]`, `pq = [(0, 2)]`.

| Step | Popped `(d, node)` | Stale? (`d > dist[node]`) | Edges relaxed | `dist[1..4]` after | `pq` after |
| :---: | :---: | :---: | :--- | :--- | :--- |
| Init | — | — | — | `[INF, 0, INF, INF]` | `[(0, 2)]` |
| 1 | `(0, 2)` | No | `2->1 (w=1): dist[1]=1`; `2->3 (w=1): dist[3]=1` | `[1, 0, 1, INF]` | `[(1, 1), (1, 3)]` |
| 2 | `(1, 1)` | No | none | `[1, 0, 1, INF]` | `[(1, 3)]` |
| 3 | `(1, 3)` | No | `3->4 (w=1): dist[4]=2` | `[1, 0, 1, 2]` | `[(2, 4)]` |
| 4 | `(2, 4)` | No | none | `[1, 0, 1, 2]` | `[]` |

Check `dist[1..4]`: no `INT_MAX` remains! `ans = max(1, 0, 1, 2) = 2`.

**Final Output:** `2`

## G. Visual Explanation

```mermaid
flowchart LR
    N2["Node 2 (dist: 0, start)"] -- "w = 1" --> N1["Node 1 (dist: 1)"]
    N2 -- "w = 1" --> N3["Node 3 (dist: 1)"]
    N3 -- "w = 1" --> N4["Node 4 (dist: 2)"]
```

The min-heap settles nodes in non-decreasing distance order: `2 (0)` -> `1 (1)` -> `3 (1)` -> `4 (2)`. The last node to receive the signal is node `4` at time `2`.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 743. Network Delay Time
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Dijkstra's shortest path algorithm using a min-heap
 * Time Complexity: O((V + E) log V)
 * Space Complexity: O(V + E)
 * Link: https://leetcode.com/problems/network-delay-time/
 */

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> adj(n + 1);

        for (auto& t : times) {
            adj[t[0]].push_back({t[1], t[2]});
        }

        vector<int> dist(n + 1, INT_MAX);

        priority_queue<pair<int, int>,
                       vector<pair<int, int>>,
                       greater<pair<int, int>>> pq;

        dist[k] = 0;
        pq.push({0, k});

        while (!pq.empty()) {
            auto [d, node] = pq.top();
            pq.pop();

            if (d > dist[node])
                continue;

            for (auto& edge : adj[node]) {
                int next = edge.first;
                int weight = edge.second;

                if (d + weight < dist[next]) {
                    dist[next] = d + weight;
                    pq.push({dist[next], next});
                }
            }
        }

        int ans = 0;

        for (int i = 1; i <= n; i++) {
            if (dist[i] == INT_MAX)
                return -1;

            ans = max(ans, dist[i]);
        }

        return ans;
    }
};
```

### Code Breakdown

- **1-indexed graph & distances:** Allocates `n + 1` slots for nodes `1..n` (index `0` unused).
- **Min-heap pair ordering:** Stores `{distance, node}` so `greater<pair<int, int>>` always pops the node with the smallest distance first.
- **Lazy deletion:** `if (d > dist[node]) continue;` discards outdated heap entries pushed before a shorter path to `node` was discovered.
- **Safe relaxation:** Since we only push finite distances and `n <= 100, wi <= 100`, `d + weight` is at most `10,000` and cannot overflow `int`.
- **Unreachable check:** Loops `1..n`; returning `-1` immediately if any node stays `INT_MAX`.

## I. Complexity Analysis

Let `V = n` and `E = times.length`.

- **Time Complexity:** `O((V + E) log V)`.
  - *Why:* Building `adj` takes `O(V + E)`. Each edge relaxation pushes at most one entry into the min-heap (at most `E` entries total), and heap push/pop operations take `O(log E) = O(log V)` (since `E <= V * (V - 1)`).
- **Space Complexity:** `O(V + E)`.
  - *Why:* The adjacency list stores `E` edges, `dist` uses `O(V)`, and the priority queue holds up to `O(E)` entries in the worst case.

## J. Key Learnings

- **Main DSA concept:** **Single-source shortest paths with non-negative weights** using **Dijkstra's Algorithm**.
- **Key observation:** The minimum time for *every* node to get the signal is the **maximum** over all nodes' shortest arrival times (and `-1` if any node is unreachable).
- **Common mistakes:**
  - Forgetting `if (d > dist[node]) continue;` (processes stale heap entries needlessly).
  - Using a max-heap (default C++ `priority_queue`) instead of a min-heap (`greater<>`).
  - Treating the edges as undirected or putting `{node, dist}` in the heap pair (wrong sorting key!).
  - Using Dijkstra when **negative** edge weights exist (use Bellman-Ford instead).
- **When to reuse this pattern:** Weighted shortest paths with non-negative weights, routing latency, minimum cost travel/delivery times.
- **Similar problems:**
  - [The Time When the Network Becomes Idle](https://leetcode.com/problems/the-time-when-the-network-becomes-idle/) (Medium)
  - [Second Minimum Time to Reach Destination](https://leetcode.com/problems/second-minimum-time-to-reach-destination/) (Hard)
