# 1971. Find if Path Exists in Graph

## A. Problem Overview

- **Problem #:** 1971
- **Title:** Find if Path Exists in Graph
- **Difficulty:** Easy
- **Topics & Patterns:** Depth-First Search, Breadth-First Search, Union-Find, Graph Theory
- **LeetCode URL:** [https://leetcode.com/problems/find-if-path-exists-in-graph/](https://leetcode.com/problems/find-if-path-exists-in-graph/)
- **C++ Solution:** [1971-find-if-path-exists-in-graph.cpp](./1971-find-if-path-exists-in-graph.cpp)

---

## B. Understand the Problem

- **What is given?**
  - `n` vertices labeled `0` to `n - 1`.
  - A list of undirected (bi-directional) edges `edges`, where `[u, v]` connects vertex `u` and vertex `v`.
  - Two vertices: `source` and `destination`.
- **What do we need to find?**
  - Whether **any** valid path exists from `source` to `destination` (length `0` counts if `source == destination`).
- **Expected output:**
  - `true` if `source` and `destination` lie in the same connected component, otherwise `false`.

---

## C. Examples

### Example 1
```text
Input: n = 3, edges = [[0,1],[1,2],[2,0]], source = 0, destination = 2
Output: true
```
**Explanation:** There are two paths from vertex `0` to vertex `2`:
- `0 → 1 → 2`
- `0 → 2`

### Example 2
```text
Input: n = 6, edges = [[0,1],[0,2],[3,5],[5,4],[4,3]], source = 0, destination = 5
Output: false
```
**Explanation:** Vertices `{0, 1, 2}` and `{3, 4, 5}` form two separate connected components, so there is no path from vertex `0` to vertex `5`.

### Constraints
- `1 <= n <= 2 * 10^(5)`
- `0 <= edges.length <= 2 * 10^(5)`
- `edges[i].length == 2`
- `0 <= ui, vi <= n - 1`
- `ui != vi`
- `0 <= source, destination <= n - 1`
- There are no duplicate edges.
- There are no self edges.

---

## D. Brute Force Approach

Without a `visited` array, recursively exploring neighbors would loop infinitely on cycles (like `0 -> 1 -> 0`). With a `visited` array, DFS/BFS is already optimal linear time — there is no slower practical baseline needed for reachability queries.

---

## E. Optimized Approach

- **Main observation:** A path exists between `source` and `destination` if and only if they belong to the same **connected component**.
- **Approach used here:**
  1. Convert the edge list into an **undirected adjacency list** `adj` (push both `u -> v` and `v -> u`).
  2. Start recursive **DFS** from `source`, marking each visited vertex so cycles don't cause infinite loops.
  3. Return `true` immediately as soon as `node == destination`; otherwise return `false` after exploring the component.
- **Alternative approaches & recursion caveat:**
  - Because `n <= 2 * 10^5`, a long chain graph (`0-1-2-...-199999`) makes recursive DFS reach depth `O(V)`, which can risk **stack overflow** on small default call stacks.
  - **Iterative BFS** (queue) or **iterative DFS** (stack) avoids recursion-depth risk entirely.
  - **Union-Find (DSU)** answers connectivity in `O(E * α(V))` time and only **`O(V)` space** (no adjacency list needed!).

---

## F. Step-by-Step Dry Run

### Trace A — Example 1: `n = 3, edges = [[0,1],[1,2],[2,0]], source = 0, destination = 2`
Adjacency list: `0: [1, 2]`, `1: [0, 2]`, `2: [1, 0]`.

| Call | `visited` Before | Action | Return |
| :--- | :--- | :--- | :---: |
| `dfs(0)` | `[F, F, F]` | Not `2`; mark `0` visited; try neighbor `1` | *(waits)* |
| `dfs(1)` | `[T, F, F]` | Not `2`; mark `1` visited; skip `0` (visited); try neighbor `2` | *(waits)* |
| `dfs(2)` | `[T, T, F]` | `node == destination (2)`! | **`true`** |
| `dfs(1)` | `[T, T, F]` | Propagates `true` immediately | **`true`** |
| `dfs(0)` | `[T, T, F]` | Propagates `true` immediately | **`true`** |

### Trace B — Example 2: `n = 6, edges = [[0,1],[0,2],[3,5],[5,4],[4,3]], source = 0, destination = 5`
Adjacency list for `source`'s component: `0: [1, 2]`, `1: [0]`, `2: [0]`.
- `dfs(0)` marks `0`, visits `1` (only neighbor `0` visited → `false`), visits `2` (only neighbor `0` visited → `false`), returns **`false`**. Vertices `{3, 4, 5}` are never visited.

---

## G. Visual Explanation

```mermaid
flowchart LR
    subgraph CompA["Component A (contains source)"]
        N0["0 (source)"] --- N1["1"]
        N0 --- N2["2"]
    end
    subgraph CompB["Component B (contains destination)"]
        N3["3"] --- N5["5 (destination)"]
        N5 --- N4["4"]
        N4 --- N3
    end
```

In Example 2, DFS starting at `0` explores `{0, 1, 2}` and stops because no edge bridges Component A to Component B, returning `false`.

---

## H. C++ Solution

```cpp
/*
 * Problem: 1971. Find if Path Exists in Graph
 * Difficulty: Easy
 * Primary Topic: Graphs
 * Approach: Adjacency list with recursive DFS reachability check
 * Time Complexity: O(V + E)
 * Space Complexity: O(V + E)
 * Link: https://leetcode.com/problems/find-if-path-exists-in-graph/
 */

class Solution {
public:
    bool validPath(int n, vector<vector<int>>& edges, int source, int destination) {
        vector<vector<int>> adj(n);

        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<bool> visited(n, false);

        return dfs(source, destination, adj, visited);
    }

    bool dfs(int node, int destination, vector<vector<int>>& adj, vector<bool>& visited) {
        if (node == destination)
            return true;

        visited[node] = true;

        for (int next : adj[node]) {
            if (!visited[next] && dfs(next, destination, adj, visited))
                return true;
        }

        return false;
    }
};
```

### Key Line Explanations
- `adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]);` — Adds both directions because edges are bi-directional.
- `if (node == destination) return true;` — Base case (also handles `source == destination` when `n == 1` and `edges` is empty!).
- `visited[node] = true;` — Prevents infinite recursion on cycles.
- `if (!visited[next] && dfs(...)) return true;` — Short-circuits immediately once any path finds `destination`.

---

## I. Complexity Analysis

- **Time Complexity:** `O(V + E)`. Building the adjacency list takes `O(V + E)`, and DFS visits each vertex and edge at most once.
- **Space Complexity:** `O(V + E)` for the adjacency list `adj`, plus `O(V)` for `visited` and the recursion call stack. *(Note: On a degenerate path of `2 * 10^5` vertices, recursive DFS uses `O(V)` stack frames.)*

---

## J. Key Learnings

- **Main DSA concept:** Fundamental graph representation (adjacency list) and DFS reachability.
- **Key observation:** Mark nodes `visited` before recursing into neighbors, and short-circuit on the first `true` return.
- **Common mistakes:**
  - Adding only `e[0] -> e[1]` instead of both directions on an undirected graph.
  - Forgetting `visited` (infinite loop on cycles).
  - Not checking `source == destination` when `edges` is empty.
- **When to reuse this pattern:** Basic reachability, connected components, and flood-fill exploration. For huge graphs or multiple connectivity queries, prefer **Union-Find** or **iterative BFS/DFS**.
- **Similar problems:**
  - [Valid Arrangement of Pairs](https://leetcode.com/problems/valid-arrangement-of-pairs/) (Hard)
  - [Paths in Maze That Lead to Same Room](https://leetcode.com/problems/paths-in-maze-that-lead-to-same-room/) (Medium)
