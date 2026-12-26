# 2097. Valid Arrangement of Pairs

## A. Problem Overview

- **Problem #:** 2097
- **Title:** Valid Arrangement of Pairs
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Depth-First Search, Graph Theory, Eulerian Path / Circuit (Hierholzer's Algorithm)
- **LeetCode URL:** [https://leetcode.com/problems/valid-arrangement-of-pairs/](https://leetcode.com/problems/valid-arrangement-of-pairs/)
- **C++ Solution:** [2097-valid-arrangement-of-pairs.cpp](./2097-valid-arrangement-of-pairs.cpp)

---

## B. Understand the Problem

- **What is given?**
  - A list of `pairs`, where each pair is `[starti, endi]`.
  - It is guaranteed that **at least one** valid arrangement exists.
- **What makes an arrangement valid?**
  - All pairs are used exactly once, and every consecutive pair links end-to-start: `end(i-1) == start(i)` for all `1 <= i < pairs.length`.
- **Graph translation:**
  - Treat each distinct integer value as a **node**.
  - Treat each pair `[start, end]` as a **directed edge** `start -> end`.
  - We want a path that uses **every directed edge exactly once** — this is the exact definition of an **Eulerian Path** (or **Eulerian Circuit** if it starts and ends at the same node)!
- **Expected output:**
  - Any valid reordered `vector<vector<int>>` of all pairs.

---

## C. Examples

### Example 1
```text
Input: pairs = [[5,1],[4,5],[11,9],[9,4]]
Output: [[11,9],[9,4],[4,5],[5,1]]
```
**Explanation:** This is a valid arrangement since `endi-1` always equals `starti`:
`end0 = 9 == 9 = start1`, `end1 = 4 == 4 = start2`, `end2 = 5 == 5 = start3`.

### Example 2
```text
Input: pairs = [[1,3],[3,2],[2,1]]
Output: [[1,3],[3,2],[2,1]]
```
**Explanation:** Every node has `in-degree == out-degree == 1` (Eulerian circuit), so `[[2,1],[1,3],[3,2]]` and `[[3,2],[2,1],[1,3]]` are also valid.

### Example 3
```text
Input: pairs = [[1,2],[1,3],[2,1]]
Output: [[1,2],[2,1],[1,3]]
```
**Explanation:** Node `1` has `out = 2, in = 1` (`out - in = 1`), so it must be the starting node. Going `1 -> 2 -> 1 -> 3` uses all 3 edges cleanly without getting stranded at `3`.

### Constraints
- `1 <= pairs.length <= 10^(5)`
- `pairs[i].length == 2`
- `0 <= starti, endi <= 10^(9)`
- `starti != endi`
- No two pairs are exactly the same.
- There exists a valid arrangement of pairs.

---

## D. Brute Force Approach

1. Backtrack over all unused pairs, picking any pair whose `start` equals the previous pair's `end`.
2. Return the first ordering that uses all `E` pairs.

- **Time Complexity:** `O(E!)` in the worst case (when many edges share vertices).
- **Space Complexity:** `O(E)` recursion depth and visited array.
- **Why optimization is needed:** With up to `10^5` pairs, backtracking cannot explore dead-end branches efficiently. Hierholzer's algorithm finds the Eulerian path in a single linear pass!

---

## E. Optimized Approach

- **Main observation (Eulerian Path theorem):**
  - If a directed graph has an Eulerian **path** (not a circuit), there is a **unique** starting vertex with `out[v] - in[v] == 1` (and a unique ending vertex with `in[v] - out[v] == 1`).
  - If it has an Eulerian **circuit**, every vertex has `out[v] == in[v]`, so **any** vertex (`pairs[0][0]`) can be the start!
  - Because node values can be up to `10^9`, use `unordered_map` instead of fixed-size arrays.
- **Why Hierholzer's post-order DFS works (the magic!):**
  - Suppose you walk greedily from `start` and hit a dead end (like `1 -> 3` in Example 3). That dead end **must** be the final node of the path!
  - By pushing `node` into `path` **after** exhausting all its outgoing edges (post-order), dead-end suffixes land at the **beginning** of `path`, and any side-cycles splice naturally into the middle!
  - Reversing `path` at the end puts every node in exact forward Eulerian order.
- **Implementation caveats to note:**
  - Recursive `dfs` reaches depth `E + 1` on a chain of `10^5` pairs; an **iterative stack** avoids potential stack-overflow risk in strict environments.
  - `unordered_map` gives **expected** `O(E)` time; adversarial hash collisions could theoretically degrade performance.
  - Checking `out[p[0]] - in[p[0]] == 1` only over `p[0]` is completely valid (the start node must have `out >= 1`, so it appears as some `p[0]`), though accessing `in[p[0]]` inserts a default `0` entry if absent.

---

## F. Step-by-Step Dry Run

### Trace A — Example 1: `pairs = [[5,1],[4,5],[11,9],[9,4]]`
- `adj`: `5:[1], 4:[5], 11:[9], 9:[4]`
- Degrees: node `11` has `out=1, in=0` (`out - in == 1`) → `start = 11`.
- `dfs` consumes `11 -> 9 -> 4 -> 5 -> 1`, unwinds pushing `1, 5, 4, 9, 11`.
- Reverse `path`: `[11, 9, 4, 5, 1]`.
- Output pairs: **`[[11,9], [9,4], [4,5], [5,1]]`**.

### Trace B — Example 3 (showing why post-order saves dead ends!): `pairs = [[1,2],[1,3],[2,1]]`
- `adj`: `1:[2, 3]`, `2:[1]`.
- `out`: `{1:2, 2:1}`, `in`: `{2:1, 3:1, 1:1}`. Start is `1` (`out[1] - in[1] = 1`).

| Step | Action | `adj[1]` | `adj[2]` | `path` (before reverse) |
| :---: | :--- | :---: | :---: | :--- |
| 1 | `dfs(1)` pops back `3`, calls `dfs(3)` | `[2]` | `[1]` | `[]` |
| 2 | `dfs(3)` has no outgoing edges → push `3` | `[2]` | `[1]` | `[3]` |
| 3 | Back in `dfs(1)`, pops `2`, calls `dfs(2)` | `[]` | `[1]` | `[3]` |
| 4 | `dfs(2)` pops `1`, calls `dfs(1)` | `[]` | `[]` | `[3]` |
| 5 | `dfs(1)` has no edges left → push `1` | `[]` | `[]` | `[3, 1]` |
| 6 | Back in `dfs(2)` → push `2` | `[]` | `[]` | `[3, 1, 2]` |
| 7 | Back in root `dfs(1)` → push `1` | `[]` | `[]` | `[3, 1, 2, 1]` |

Reverse `path` → `[1, 2, 1, 3]` → pairs **`[[1,2], [2,1], [1,3]]`**! Even though `1 -> 3` was visited first, post-order placed `3` at the end automatically.

---

## G. Visual Explanation

```mermaid
flowchart LR
    N11["11 (out-in = +1, start)"] --> N9["9 (balanced)"]
    N9 --> N4["4 (balanced)"]
    N4 --> N5["5 (balanced)"]
    N5 --> N1["1 (in-out = +1, end)"]
```

In Example 1, degrees immediately pinpoint node `11` as the only valid start. In graphs with branches or loops (like Example 3), Hierholzer's post-order DFS splices cycles seamlessly before reversing the vertex sequence.

---

## H. C++ Solution

```cpp
/*
 * Problem: 2097. Valid Arrangement of Pairs
 * Difficulty: Hard
 * Primary Topic: Graphs
 * Approach: Hierholzer's DFS algorithm finding Eulerian path
 * Time Complexity: O(E)
 * Space Complexity: O(V + E)
 * Link: https://leetcode.com/problems/valid-arrangement-of-pairs/
 */

class Solution {
public:
    unordered_map<int, vector<int>> adj;
    unordered_map<int, int> in, out;
    vector<int> path;

    void dfs(int node) {
        while (!adj[node].empty()) {
            int next = adj[node].back();
            adj[node].pop_back();
            dfs(next);
        }

        path.push_back(node);
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        for (auto &p : pairs) {
            adj[p[0]].push_back(p[1]);
            out[p[0]]++;
            in[p[1]]++;
        }

        int start = pairs[0][0];

        for (auto &p : pairs) {
            if (out[p[0]] - in[p[0]] == 1) {
                start = p[0];
                break;
            }
        }

        dfs(start);
        reverse(path.begin(), path.end());

        vector<vector<int>> ans;

        for (int i = 1; i < path.size(); i++) {
            ans.push_back({path[i - 1], path[i]});
        }

        return ans;
    }
};
```

### Key Line Explanations
- `adj[node].pop_back();` — Removes each directed edge immediately upon traversal in `O(1)` so no edge is used twice.
- `path.push_back(node);` — Post-order insertion places dead ends first (which become the end after reversing).
- `if (out[p[0]] - in[p[0]] == 1)` — Picks the unique start node for an Eulerian path; if none exists, `pairs[0][0]` starts the Eulerian circuit.
- `reverse(path.begin(), path.end());` — Converts post-order sequence into forward traversal order.
- `ans.push_back({path[i - 1], path[i]});` — Converts vertex sequence `v0, v1, ..., vE` back into `E` pairs.

---

## I. Complexity Analysis

- **Time Complexity:** Expected `O(E)`, where `E = pairs.length`. Each edge is inserted into `adj`, popped once, and emitted once (using hash maps with `O(1)` average operations).
- **Space Complexity:** `O(V + E)` for `adj`, `in`, `out`, `path`, and the DFS call stack (up to `E + 1` frames recursively).

---

## J. Key Learnings

- **Main DSA concept:** Eulerian path/circuit in a directed graph using **Hierholzer's algorithm**.
- **Key observation:** Post-order DFS + reverse handles dead ends and cycles automatically without backtracking.
- **Common mistakes:**
  - Pushing `node` in **pre-order** instead of **post-order** (gets stuck at dead ends like Example 3!).
  - Starting at an arbitrary node when a node with `out - in == 1` exists.
  - Trying to allocate a vector indexed by node values (fails since values go up to `10^9`).
- **When to reuse this pattern:** "Use every edge / ticket / domino / pair exactly once in a continuous chain."
- **Similar problems:**
  - [Reconstruct Itinerary](https://leetcode.com/problems/reconstruct-itinerary/) (Hard)
  - [Find if Path Exists in Graph](https://leetcode.com/problems/find-if-path-exists-in-graph/) (Easy)
