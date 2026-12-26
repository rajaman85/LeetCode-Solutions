# 787. Cheapest Flights Within K Stops

## A. Problem Overview

- **Problem #:** 787
- **Title:** Cheapest Flights Within K Stops
- **Difficulty:** Medium
- **Topics & Patterns:** Dynamic Programming, Depth-First Search, Breadth-First Search, Graph Theory, Heap (Priority Queue), Shortest Path (Bellman-Ford with limited edges)
- **LeetCode URL:** [https://leetcode.com/problems/cheapest-flights-within-k-stops/](https://leetcode.com/problems/cheapest-flights-within-k-stops/)
- **C++ Solution:** [0787-cheapest-flights-within-k-stops.cpp](./0787-cheapest-flights-within-k-stops.cpp)

---

## B. Understand the Problem

- **What is given?**
  - `n` cities labeled `0` to `n - 1`.
  - Directed weighted edges `flights`, where `[from, to, price]` is a one-way flight costing `price`.
  - A starting city `src`, a destination city `dst`, and a maximum number of intermediate stops `k`.
- **What do we need to find?**
  - The minimum total flight price from `src` to `dst` using **at most `k` stops**.
- **Important conditions:**
  - `k` intermediate stops means at most **`k + 1` flights (edges)**.
    - `k = 0` → direct flight only (1 edge).
    - `k = 1` → at most 1 layover (2 edges).
  - If no valid route exists within `k` stops, return `-1`.
  - A cheaper route that uses more than `k` stops is **invalid** and must not be chosen.
- **Expected output:**
  - A single integer: the cheapest valid cost, or `-1`.

---

## C. Examples

### Example 1
```text
Input: n = 4, flights = [[0,1,100],[1,2,100],[2,0,100],[1,3,600],[2,3,200]], src = 0, dst = 3, k = 1
Output: 700
```
**Explanation:** The optimal path with at most 1 stop from city `0` to `3` is `0 -> 1 -> 3`, with cost `100 + 600 = 700`. The cheaper path `0 -> 1 -> 2 -> 3` costs `400`, but it is invalid because it uses 2 stops (`1` and `2`).

### Example 2
```text
Input: n = 3, flights = [[0,1,100],[1,2,100],[0,2,500]], src = 0, dst = 2, k = 1
Output: 200
```
**Explanation:** With at most 1 stop, taking `0 -> 1 -> 2` gives cost `100 + 100 = 200`, which beats the direct flight `0 -> 2` (`500`).

### Example 3
```text
Input: n = 3, flights = [[0,1,100],[1,2,100],[0,2,500]], src = 0, dst = 2, k = 0
Output: 500
```
**Explanation:** With `0` stops allowed, only the direct flight `0 -> 2` is valid, costing `500`.

### Constraints
- `2 <= n <= 100`
- `0 <= flights.length <= (n * (n - 1) / 2)`
- `flights[i].length == 3`
- `0 <= fromi, toi < n`
- `fromi != toi`
- `1 <= pricei <= 10^(4)`
- There will not be any multiple flights between two cities.
- `0 <= src, dst, k < n`
- `src != dst`

---

## D. Brute Force Approach

1. Run DFS/backtracking from `src`, exploring every possible route to `dst`.
2. Track `stops` used so far and running `cost`.
3. Stop exploring a branch once `stops > k` (or if it revisits a city in the current path).
4. Whenever reaching `dst`, update `minCost = min(minCost, cost)`.
5. Return `-1` if `dst` was never reached.

- **Time Complexity:** Exponential in the worst case (`O(n^(k+1))` paths on dense graphs).
- **Space Complexity:** `O(n + E)` for the adjacency list and recursion stack.
- **Why optimization is needed:** Many routes reach the same intermediate city with the same (or fewer) stops, so brute force recomputes overlapping subproblems repeatedly.

---

## E. Optimized Approach

- **Main observation:** Standard Bellman-Ford relaxes all edges `V - 1` times to find shortest paths of up to `V - 1` edges. Here, we only want paths of **at most `k + 1` edges** — so running Bellman-Ford for **exactly `k + 1` iterations** directly enforces the stop limit!
- **Why we need `temp` (the crucial trick):**
  - If we updated `dist[v]` in-place during iteration `i`, a later flight `[v, w, price]` in the *same* iteration could read the freshly updated `dist[v]` and chain multiple flights in a single round — violating the `k` stop limit.
  - Copying `vector<int> temp = dist;` freezes the previous round's costs, ensuring round `i` only adds **at most 1 new flight** onto paths of length `<= i`.
- **Data structures:** Two 1D arrays `dist` and `temp` of size `n`, initialized to `INT_MAX` except `dist[src] = 0`.
- **Beginner intuition:** Think of round `i` as asking: *"Knowing the cheapest ticket to every city using at most `i` flights, what is the cheapest way to take one more flight to each destination?"*
- **Alternative textbook approach:** A modified Dijkstra or level-by-level BFS tracking `(city, stops, cost)` also works well and can prune early when `flights` is sparse; Bellman-Ford with `temp` is shorter, cleaner, and immune to stop-count priority-queue pitfalls.

---

## F. Step-by-Step Dry Run

Tracing **Example 1**: `n = 4`, `flights = [[0,1,100],[1,2,100],[2,0,100],[1,3,600],[2,3,200]]`, `src = 0`, `dst = 3`, `k = 1` (loops `i = 0, 1`).

Initial state: `dist = [0, INF, INF, INF]`

| Round (`i`) | Max Flights | Flight `[u, v, p]` | `dist[u]` | Update `temp[v]`? | `temp` After Edge |
| :---: | :---: | :---: | :---: | :--- | :--- |
| 0 | 1 | `[0, 1, 100]` | `0` | Yes: `min(INF, 0 + 100) = 100` | `[0, 100, INF, INF]` |
| 0 | 1 | `[1, 2, 100]` | `INF` | Skip (`u` unreachable) | `[0, 100, INF, INF]` |
| 0 | 1 | `[2, 0, 100]` | `INF` | Skip (`u` unreachable) | `[0, 100, INF, INF]` |
| 0 | 1 | `[1, 3, 600]` | `INF` | Skip (`u` unreachable) | `[0, 100, INF, INF]` |
| 0 | 1 | `[2, 3, 200]` | `INF` | Skip (`u` unreachable) | `[0, 100, INF, INF]` |
| **End 0** | — | — | — | `dist = temp` | **`[0, 100, INF, INF]`** |
| 1 | 2 | `[0, 1, 100]` | `0` | No: `min(100, 100) = 100` | `[0, 100, INF, INF]` |
| 1 | 2 | `[1, 2, 100]` | `100` | Yes: `min(INF, 100 + 100) = 200` | `[0, 100, 200, INF]` |
| 1 | 2 | `[2, 0, 100]` | `INF` | Skip (reads `dist[2]`, not `temp[2]`) | `[0, 100, 200, INF]` |
| 1 | 2 | `[1, 3, 600]` | `100` | Yes: `min(INF, 100 + 600) = 700` | `[0, 100, 200, 700]` |
| 1 | 2 | `[2, 3, 200]` | `INF` | Skip (prevents 2-stop `0->1->2->3`) | `[0, 100, 200, 700]` |
| **End 1** | — | — | — | `dist = temp` | **`[0, 100, 200, 700]`** |

Final check: `dist[3] = 700 != INT_MAX` → returns **`700`**.

---

## G. Visual Explanation

```mermaid
flowchart LR
    C0["City 0 (src)"] -->|"100"| C1["City 1"]
    C1 -->|"100"| C2["City 2"]
    C2 -->|"100"| C0
    C1 -->|"600 (valid: 1 stop)"| C3["City 3 (dst)"]
    C2 -->|"200 (blocked: 2 stops)"| C3
```

Because `temp` freezes distances from the previous round, round 0 unlocks only City `1` (cost `100`), and round 1 unlocks City `2` (cost `200`) and City `3` (cost `700`). The edge `2 -> 3` (`200`) cannot be used until a hypothetical round 2, so the algorithm correctly returns `700`.

---

## H. C++ Solution

```cpp
/*
 * Problem: 787. Cheapest Flights Within K Stops
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Bellman-Ford relaxation for exactly k + 1 edges
 * Time Complexity: O(k * (V + E))
 * Space Complexity: O(V)
 * Link: https://leetcode.com/problems/cheapest-flights-within-k-stops/
 */

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<int> dist(n, INT_MAX);
        dist[src] = 0;

        for (int i = 0; i <= k; i++) {
            vector<int> temp = dist;

            for (auto& flight : flights) {
                int u = flight[0];
                int v = flight[1];
                int price = flight[2];

                if (dist[u] != INT_MAX) {
                    temp[v] = min(temp[v], dist[u] + price);
                }
            }

            dist = temp;
        }

        return dist[dst] == INT_MAX ? -1 : dist[dst];
    }
};
```

### Key Line Explanations
- `vector<int> dist(n, INT_MAX); dist[src] = 0;` — Marks all cities unreachable except the starting city (cost `0`).
- `for (int i = 0; i <= k; i++)` — Runs `k + 1` iterations because at most `k` stops allow at most `k + 1` flights.
- `vector<int> temp = dist;` — Snapshots the previous iteration's costs so updates don't cascade within the same round.
- `if (dist[u] != INT_MAX)` — Avoids integer overflow when computing `dist[u] + price` on unreachable cities.
- `temp[v] = min(temp[v], dist[u] + price);` — Relaxes flight `u -> v` using the old `dist[u]` and writes into `temp[v]`.
- `return dist[dst] == INT_MAX ? -1 : dist[dst];` — Converts unreachable sentinel back to `-1`.

---

## I. Complexity Analysis

- **Time Complexity:** `O((k + 1) * (V + E))` (commonly written `O(k * (V + E))` for `k >= 1`), where `V = n` and `E = flights.length`. Each of the `k + 1` iterations copies `dist` in `O(V)` and scans every flight in `O(E)`.
- **Space Complexity:** `O(V)` for the `dist` and `temp` vectors of length `n`. No adjacency list is needed because we iterate over `flights` directly.

*(Overflow note: max valid path cost is at most `100 * 10^4 = 10^6`, well below `INT_MAX`.)*

---

## J. Key Learnings

- **Main DSA concept:** Constrained shortest path using bounded Bellman-Ford.
- **Key observation:** Number of relaxation rounds equals the maximum number of edges allowed, **provided** you copy `dist` into `temp` each round.
- **Common mistakes:**
  - Updating `dist` in-place (lets a single round use multiple edges and breaks the `k` stop constraint).
  - Looping `i < k` instead of `i <= k` (forgets that `k` stops = `k + 1` flights).
  - Forgetting `dist[u] != INT_MAX`, causing signed integer overflow.
  - Using naive Dijkstra indexed only by `node` (it can discard a slightly costlier path with *fewer* stops that later reaches `dst` validly).
- **When to reuse this pattern:** Any shortest-path problem with an explicit hop/stop/edge-count limit (or negative edge weights).
- **Similar problems:**
  - [Maximum Vacation Days](https://leetcode.com/problems/maximum-vacation-days/) (Hard)
  - [Minimum Cost to Reach City With Discounts](https://leetcode.com/problems/minimum-cost-to-reach-city-with-discounts/) (Medium)
