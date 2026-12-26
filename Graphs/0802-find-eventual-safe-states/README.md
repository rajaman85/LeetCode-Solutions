# 802. Find Eventual Safe States

## A. Problem Overview

- **Problem #:** 802
- **Title:** Find Eventual Safe States
- **Difficulty:** Medium
- **Topics & Patterns:** Depth-First Search, Breadth-First Search, Graph Theory, Topological Sort (Three-color DFS cycle detection)
- **LeetCode URL:** [https://leetcode.com/problems/find-eventual-safe-states/](https://leetcode.com/problems/find-eventual-safe-states/)
- **C++ Solution:** [0802-find-eventual-safe-states.cpp](./0802-find-eventual-safe-states.cpp)

---

## B. Understand the Problem

- **What is given?**
  - A directed graph of `n` nodes (`0` to `n - 1`) represented as an adjacency list `graph`, where `graph[i]` contains all outgoing neighbors of node `i`.
  - The graph may contain cycles and self-loops.
- **Key definitions:**
  - **Terminal node:** A node with no outgoing edges (`graph[i]` is empty).
  - **Safe node:** A node from which *every* possible path eventually ends at a terminal node (equivalently, it cannot reach any cycle).
- **What do we need to find?**
  - All safe nodes in the graph.
- **Expected output:**
  - A sorted (ascending) vector of all safe node indices.

---

## C. Examples

### Example 1
```text
Input: graph = [[1,2],[2,3],[5],[0],[5],[],[]]
Output: [2,4,5,6]
```
**Explanation:** Nodes `5` and `6` are terminal nodes (no outgoing edges). Every path starting at nodes `2`, `4`, `5`, and `6` leads to either node `5` or `6`. Nodes `0`, `1`, and `3` can enter the cycle `0 -> 1 -> 3 -> 0`, so they are unsafe.

### Example 2
```text
Input: graph = [[1,2,3,4],[1,2],[3,4],[0,4],[]]
Output: [4]
```
**Explanation:** Only node `4` is a terminal node, and every other node can reach a cycle (node `1` even has a self-loop `1 -> 1`).

### Constraints
- `n == graph.length`
- `1 <= n <= 10^(4)`
- `0 <= graph[i].length <= n`
- `0 <= graph[i][j] <= n - 1`
- `graph[i]` is sorted in a strictly increasing order.
- The graph may contain self-loops.
- The number of edges in the graph will be in the range `[1, 4 * 10^(4)]`.

---

## D. Brute Force Approach

1. For every node `i` from `0` to `n - 1`, run a fresh DFS starting from `i` tracking the current path's `visited` set.
2. If any outgoing path revisits a node on the current path, `i` is unsafe; otherwise, if all paths terminate, `i` is safe.

- **Time Complexity:** `O(V * (V + E))` (or even worse without memoizing safe/unsafe outcomes across branches).
- **Space Complexity:** `O(V)` for the recursion stack and visited array.
- **Why optimization is needed:** Multiple starting nodes share the same subgraphs. Without caching whether a node is already proven safe or unsafe, we re-explore the same edges over and over.

---

## E. Optimized Approach

- **Main observation:** A node is **safe** if and only if no path starting from it can enter a **cycle** (including self-loops).
- **Data structure:** A single `state` vector of size `n` with three colors:
  - `0` = **Unvisited** (not explored yet)
  - `1` = **Visiting / Unsafe** (currently on the active DFS stack, *or* already confirmed to reach a cycle)
  - `2` = **Safe** (all outgoing paths have been verified cycle-free)
- **Subtle & clever detail in this code:** When `dfs(next)` returns `false`, `dfs(node)` immediately returns `false` **without changing `state[node]` away from `1`**. That means state `1` serves double duty:
  1. It catches back-edges (cycles and self-loops) during the current DFS.
  2. It permanently memoizes confirmed-unsafe nodes so any later visit returns `false` in `O(1)`!
- **Why the output is automatically sorted:** We loop `for (int i = 0; i < n; i++)` and push `i` whenever `dfs(i)` returns `true`.
- **Alternative textbook approach:** Reverse all edges and run **Kahn's topological sort** starting from terminal nodes (`outdegree == 0`). That avoids recursion entirely (zero stack-overflow risk on deep graphs) in `O(V + E)` time and `O(V + E)` space.

---

## F. Step-by-Step Dry Run

Tracing **Example 1**: `graph = [[1,2],[2,3],[5],[0],[5],[],[]]`

Initial: `state = [0, 0, 0, 0, 0, 0, 0]`, `ans = []`

| Outer `i` | DFS Trace & State Transitions | Returns | `state` After | `ans` |
| :---: | :--- | :---: | :--- | :--- |
| `0` | `0(1) -> 1(1) -> 2(1) -> 5(1)->5(2)` then `2(2)`; back to `1`: `3(1) -> 0` hits `state[0]==1` (cycle!) -> `3` stays `1`, `1` stays `1`, `0` stays `1` | `false` | `[1, 1, 2, 1, 0, 2, 0]` | `[]` |
| `1` | Hits `state[1] == 1` immediately | `false` | `[1, 1, 2, 1, 0, 2, 0]` | `[]` |
| `2` | Hits `state[2] == 2` immediately | `true` | `[1, 1, 2, 1, 0, 2, 0]` | `[2]` |
| `3` | Hits `state[3] == 1` immediately | `false` | `[1, 1, 2, 1, 0, 2, 0]` | `[2]` |
| `4` | `4(1) -> 5` hits `state[5] == 2` -> `4(2)` | `true` | `[1, 1, 2, 1, 2, 2, 0]` | `[2, 4]` |
| `5` | Hits `state[5] == 2` immediately | `true` | `[1, 1, 2, 1, 2, 2, 0]` | `[2, 4, 5]` |
| `6` | `6(1)`, no outgoing edges -> `6(2)` | `true` | `[1, 1, 2, 1, 2, 2, 2]` | `[2, 4, 5, 6]` |

Result: **`[2, 4, 5, 6]`**.

---

## G. Visual Explanation

```mermaid
flowchart TD
    N0["0 (Unsafe: cycle)"] --> N1["1 (Unsafe: cycle)"]
    N0 --> N2["2 (Safe)"]
    N1 --> N2
    N1 --> N3["3 (Unsafe: cycle)"]
    N3 --> N0
    N2 --> N5["5 (Terminal / Safe)"]
    N4["4 (Safe)"] --> N5
    N6["6 (Terminal / Safe)"]
```

Nodes `0 -> 1 -> 3 -> 0` form a cycle, so `0`, `1`, and `3` stay marked `1` (unsafe). Nodes `5` and `6` have no outgoing edges, so they become `2` (safe), which pulls nodes `2` and `4` into state `2` as well.

---

## H. C++ Solution

```cpp
/*
 * Problem: 802. Find Eventual Safe States
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Three-color DFS detecting nodes without cycles
 * Time Complexity: O(V + E)
 * Space Complexity: O(V)
 * Link: https://leetcode.com/problems/find-eventual-safe-states/
 */

class Solution {
public:
    vector<int> state;

    bool dfs(int node, vector<vector<int>>& graph) {
        if (state[node] == 1)
            return false;

        if (state[node] == 2)
            return true;

        state[node] = 1;

        for (int next : graph[node]) {
            if (!dfs(next, graph))
                return false;
        }

        state[node] = 2;
        return true;
    }

    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        state.assign(n, 0);

        vector<int> ans;

        for (int i = 0; i < n; i++) {
            if (dfs(i, graph))
                ans.push_back(i);
        }

        return ans;
    }
};
```

### Key Line Explanations
- `if (state[node] == 1) return false;` — Either we looped back to an ancestor on the current path (cycle/self-loop) or hit a previously confirmed unsafe node.
- `if (state[node] == 2) return true;` — Reuses the memoized result for already-verified safe nodes.
- `state[node] = 1;` — Marks `node` as "currently visiting" before recursing on its neighbors.
- `for (int next : graph[node])` — Checks every outgoing edge; if even one neighbor is unsafe, `node` is unsafe and returns `false` while staying in state `1`.
- `state[node] = 2;` — Only reached if every neighbor returned `true` (safe) or there were no outgoing edges (terminal node).
- `for (int i = 0; i < n; i++)` — Evaluates nodes in ascending order so `ans` is naturally sorted.

---

## I. Complexity Analysis

- **Time Complexity:** `O(V + E)`. Each node transitions from `0 -> 1` once and at most `1 -> 2` once, so its outgoing edges are scanned at most once across all DFS calls.
- **Space Complexity:** `O(V)` for the `state` vector and the DFS recursion stack (up to depth `V` in a chain graph). The input graph is used directly without reversal.

---

## J. Key Learnings

- **Main DSA concept:** Three-color DFS for directed cycle detection with memoization.
- **Key observation:** Leaving a failed node in state `1` cleanly merges "currently on stack" and "confirmed unsafe" into one color.
- **Common mistakes:**
  - Using only a 2-state `visited` array (cannot distinguish a node currently on the recursion path from a finished safe node).
  - Forgetting that nodes with *one* safe path and *one* cyclic path are still **unsafe**.
  - Sorting the answer unnecessarily when iterating `0..n-1` already keeps it sorted.
- **When to reuse this pattern:** Directed graph cycle detection, finding nodes that can never reach a cycle, or checking course prerequisites / deadlocks.
- **Similar problems:**
  - [Build a Matrix With Conditions](https://leetcode.com/problems/build-a-matrix-with-conditions/) (Hard)
  - Course Schedule (207) / Course Schedule II (210)
