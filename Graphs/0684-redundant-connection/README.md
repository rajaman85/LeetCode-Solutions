# 684. Redundant Connection

## A. Problem Overview

- **Problem #:** 684
- **Title:** Redundant Connection
- **Difficulty:** Medium
- **Topics & Patterns:** Depth-First Search (DFS), Breadth-First Search (BFS), Union-Find (Disjoint Set Union), Graph Theory
- **LeetCode URL:** [https://leetcode.com/problems/redundant-connection/](https://leetcode.com/problems/redundant-connection/)
- **C++ Solution:** [0684-redundant-connection.cpp](./0684-redundant-connection.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

## B. Understand the Problem

- **What is given?**
  - A graph with `n` nodes labeled `1` to `n` that started as a **tree** (connected, acyclic, `n - 1` edges) and had **one extra edge** added, giving `n` edges in total.
  - The edges are provided in an array `edges` where `edges[i] = [ai, bi]`.
- **What do we need to find?**
  - An edge that can be removed so the remaining graph is a tree again.
- **Conditions:**
  - If multiple edges could be removed (i.e., any edge belonging to the cycle), return the one that appears **last in `edges`**.
- **Expected output:**
  - A 2-element vector `[a, b]` representing the redundant edge.

## C. Examples

### Example 1

```
Input: edges = [[1,2],[1,3],[2,3]]
Output: [2,3]
```

Adding `[1,2]` and `[1,3]` creates a valid tree `2 - 1 - 3`. Edge `[2,3]` connects two vertices that are already connected, closing the cycle `1 - 2 - 3 - 1`.

### Example 2

```
Input: edges = [[1,2],[2,3],[3,4],[1,4],[1,5]]
Output: [1,4]
```

Edges `[1,2]`, `[2,3]`, `[3,4]` form path `1 - 2 - 3 - 4`. Edge `[1,4]` closes the cycle `1 - 2 - 3 - 4 - 1`. Even though `[1,2]`, `[2,3]`, `[3,4]`, and `[1,4]` are all on the cycle, `[1,4]` occurs **last** in `edges`.

### Constraints

- `n == edges.length`
- `3 <= n <= 1000`
- `edges[i].length == 2`
- `1 <= ai < bi <= edges.length`
- `ai != bi`
- There are no repeated edges.
- The given graph is connected.

## D. Brute Force Approach

1. For each edge `edges[i]` from right to left (so the first valid one is the last in `edges`), temporarily remove it and run BFS/DFS to check if the remaining `n - 1` edges still keep all `n` nodes connected.
2. Or before inserting each edge `[u, v]`, run DFS on the current graph to check whether `v` is already reachable from `u`.

- **Time Complexity:** `O(n^2)` (running an `O(n)` DFS/BFS up to `n` times).
- **Space Complexity:** `O(n)` for the adjacency list and visited array.
- **Why optimization is needed:** Re-scanning the graph for every edge repeats connectivity queries. **Disjoint Set Union (Union-Find)** tracks connected components incrementally in nearly `O(1)` amortized time per edge!

## E. Optimized Approach

- **Main observation:** There is a **unique cycle** in a tree plus one edge. Process `edges` strictly from left to right, adding each edge to a **Disjoint Set Union (DSU)** structure:
  - Before merging `[a, b]`, check if `find(a) == find(b)`.
  - If they have **different** roots, merge them (`unite` returns `true`).
  - If they already share the **same** root, edge `[a, b]` closes the cycle!
- **Why returning the FIRST cycle-closing edge returns the LAST cycle edge in input:** All other edges of the cycle appeared *earlier* in `edges` and were successfully merged into one path connecting `a` and `b`. Therefore, the edge that finally sees `find(a) == find(b)` is guaranteed to be the **last** edge of the cycle in `edges`.
- **Two classic DSU optimizations used:**
  1. **Path compression** in `find(x)`: flattens trees by pointing every visited node directly to its root.
  2. **Union by size** in `unite(a, b)`: always attaches the smaller component under the larger component's root, keeping trees shallow.
- **Data structures:** `parent` array (size `n + 1`, 1-indexed) and `sz` array (component sizes, initialized to `1`).
- **Beginner intuition:** Think of each node starting as its own island group. Each edge builds a bridge uniting two groups. The first bridge connecting two nodes that are **already** in the same group creates a loop — that bridge is the redundant one!

## F. Step-by-Step Dry Run

Input (**Example 2**): `edges = [[1,2],[2,3],[3,4],[1,4],[1,5]]` (`n = 5`)

Initial state: `parent = [0, 1, 2, 3, 4, 5]` (index `0` unused), `sz = [1, 1, 1, 1, 1, 1]`.

| Step | Edge `[u, v]` | `find(u)` | `find(v)` | Same root? | Action | `parent[1..5]` | `sz[1..5]` |
| :---: | :---: | :---: | :---: | :---: | :--- | :--- | :--- |
| 1 | `[1, 2]` | `1` | `2` | No | `sz[1]==sz[2]`: attach `2` under `1` | `[1, 1, 3, 4, 5]` | `[2, 1, 1, 1, 1]` |
| 2 | `[2, 3]` | `1` | `3` | No | `sz[1]>sz[3]`: attach `3` under `1` | `[1, 1, 1, 4, 5]` | `[3, 1, 1, 1, 1]` |
| 3 | `[3, 4]` | `1` | `4` | No | `sz[1]>sz[4]`: attach `4` under `1` | `[1, 1, 1, 1, 5]` | `[4, 1, 1, 1, 1]` |
| 4 | `[1, 4]` | `1` | `1` | **Yes** | `unite` returns `false` -> **return `[1, 4]`** | — | — |

Edge `[1, 5]` is never even needed because `[1, 4]` is already detected as the cycle-closing edge.

**Output:** `[1, 4]`

## G. Visual Explanation

```mermaid
flowchart LR
    N1["1 (root)"] --- N2["2"]
    N2 --- N3["3"]
    N3 --- N4["4"]
    N1 -. "REDUNDANT [1,4]: find(1)==find(4)" .- N4
    N1 --- N5["5"]
```

As edges are processed left to right, `[1,2]`, `[2,3]`, and `[3,4]` join `{1, 2, 3, 4}` into one component rooted at `1`. When `[1,4]` arrives, both endpoints already share root `1`, pinpointing `[1,4]` as the redundant edge.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 684. Redundant Connection
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Disjoint Set Union (Union-Find) finding first cycle edge
 * Time Complexity: O(n * alpha(n))
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/redundant-connection/
 */

class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b)
            return false;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];

        return true;
    }

    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();

        parent.resize(n + 1);
        sz.assign(n + 1, 1);

        for (int i = 0; i <= n; i++)
            parent[i] = i;

        for (auto& e : edges) {
            if (!unite(e[0], e[1]))
                return e;
        }

        return {};
    }
};
```

### Code Breakdown

- **`find(x)` with path compression:** Recursively finds the root of `x` and rewires `parent[x]` directly to that root, accelerating all future lookups.
- **`unite(a, b)` with union by size:** Returns `false` if `a` and `b` already share a root (cycle detected!); otherwise attaches the smaller tree under the larger tree and updates `sz[a]`.
- **1-indexed initialization:** Allocates `n + 1` slots because node labels range from `1` to `n` (index `0` is simply unused). Note that `parent` and `sz` are cleanly reassigned on every call, so reusing the `Solution` object is safe.
- **Scan order:** Loops through `edges` in order and returns the first edge where `!unite(e[0], e[1])`.

## I. Complexity Analysis

Let `n = edges.length` (equal to the number of nodes and edges).

- **Time Complexity:** `O(n * α(n))`, where `α` is the inverse Ackermann function (effectively `<= 4` for all realistic `n`, so practically `O(n)`).
  - *Why:* Initializing `parent` and `sz` takes `O(n)`, and performing up to `n` `unite` operations with both path compression and union by size runs in `O(n * α(n))`.
- **Space Complexity:** `O(n)`.
  - *Why:* `parent` and `sz` each store `n + 1` integers, and recursion depth in `find` is `O(log n)` (even better with compression).

## J. Key Learnings

- **Main DSA concept:** **Cycle detection in an undirected graph** using **Disjoint Set Union (Union-Find)**.
- **Key observation:** In a graph formed by a tree plus one extra edge, the first edge whose endpoints already belong to the same DSU component is uniquely the **last** cycle edge in the input order.
- **Common mistakes:**
  - Allocating size `n` instead of `n + 1` for 1-indexed nodes (`1..n`), causing out-of-bounds access.
  - Checking `parent[a] == parent[b]` instead of `find(a) == find(b)` (stale parent pointers miss true roots!).
  - Omitting union by size/rank or path compression, degrading worst-case complexity.
- **When to reuse this pattern:** Dynamic connectivity, detecting cycles in undirected graphs, Kruskal's MST, merging equivalence classes/accounts.
- **Similar problems:**
  - [Redundant Connection II](https://leetcode.com/problems/redundant-connection-ii/) (Hard)
  - [Accounts Merge](https://leetcode.com/problems/accounts-merge/) (Medium)
  - [Maximum Employees to Be Invited to a Meeting](https://leetcode.com/problems/maximum-employees-to-be-invited-to-a-meeting/) (Hard)
  - [Shortest Cycle in a Graph](https://leetcode.com/problems/shortest-cycle-in-a-graph/) (Hard)
