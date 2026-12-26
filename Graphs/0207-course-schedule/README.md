# 207. Course Schedule

## A. Problem Overview

- **Problem #:** 207
- **Title:** Course Schedule
- **Difficulty:** Medium
- **Topics & Patterns:** Depth-First Search (DFS), Breadth-First Search (BFS), Graph Theory, Topological Sort, Directed Acyclic Graph (DAG), Kahn's Algorithm
- **LeetCode URL:** [https://leetcode.com/problems/course-schedule/](https://leetcode.com/problems/course-schedule/)
- **C++ Solution:** [0207-course-schedule.cpp](./0207-course-schedule.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

## B. Understand the Problem

- **What is given?**
  - `numCourses` courses labeled `0` to `numCourses - 1`.
  - A list `prerequisites` where each pair `[ai, bi]` means: you **must finish course `bi` before taking course `ai`**.
- **What do we need to find?**
  - Whether it is possible to finish **all** `numCourses` courses.
- **Conditions:**
  - A course can only be taken once all of its prerequisites are completed.
  - A circular dependency (cycle), such as `0` requires `1` and `1` requires `0`, makes finishing impossible.
- **Expected output:**
  - `true` if all courses can be finished; `false` otherwise.

## C. Examples

### Example 1

```
Input: numCourses = 2, prerequisites = [[1,0]]
Output: true
Explanation: There are a total of 2 courses to take.
To take course 1 you should have finished course 0. So it is possible.
```

Directed edge is `0 -> 1`. Take course `0` first, then course `1`. No cycle exists.

### Example 2

```
Input: numCourses = 2, prerequisites = [[1,0],[0,1]]
Output: false
Explanation: There are a total of 2 courses to take.
To take course 1 you should have finished course 0, and to take course 0 you should also have finished course 1. So it is impossible.
```

Directed edges are `0 -> 1` and `1 -> 0`, forming a cycle. Neither course ever reaches `0` remaining prerequisites.

### Constraints

- `1 <= numCourses <= 2000`
- `0 <= prerequisites.length <= 5000`
- `prerequisites[i].length == 2`
- `0 <= ai, bi < numCourses`
- All the pairs `prerequisites[i]` are unique.

## D. Brute Force Approach

1. Try every possible permutation of courses (`numCourses!`) and check whether every prerequisite constraint is respected.
2. Or run a naive DFS from every single node from scratch without memoizing/coloring visited states, which re-explores shared subgraphs exponentially many times.

- **Time Complexity:** `O(V!)` for permutations (or exponential for uncached DFS).
- **Space Complexity:** `O(V + E)`.
- **Why optimization is needed:** With `numCourses = 2000`, checking permutations is impossible. We only need to detect whether the directed graph is a **DAG** (contains no cycle).

## E. Optimized Approach

- **Main observation:** Model each prerequisite `[a, b]` as a directed edge `b -> a` ("`b` unlocks `a`"). Finishing all courses is possible **if and only if** the graph has **no directed cycle** — i.e., it admits a valid **topological ordering**.
- **Kahn's Algorithm (BFS Topological Sort):**
  1. Compute `indegree[v]` = number of prerequisites still needed before taking course `v`.
  2. Push all courses with `indegree == 0` into a queue `q` (they can be taken right away!).
  3. Repeatedly pop a course `node`, increment `count`, and for each unlocked course `next` in `adj[node]`:
     - Decrement `indegree[next]` (one prerequisite done!).
     - If `indegree[next]` drops to `0`, push `next` into `q`.
  4. When `q` empties, return `count == numCourses`.
- **Why it detects cycles:** Every node inside a cycle (or blocked behind a cycle) always has at least one unfinished prerequisite, so its `indegree` never hits `0` and it is never pushed to `q`. Therefore `count < numCourses`.
- **Data structures:**
  - `vector<vector<int>> adj(numCourses)` (adjacency list).
  - `vector<int> indegree(numCourses, 0)`.
  - `queue<int> q`.
- **Alternative approach:** 3-state DFS cycle detection (`0 = unvisited`, `1 = visiting on current path`, `2 = completely processed`) also runs in `O(V + E)` time and space.

## F. Step-by-Step Dry Run

### Trace 1 — Acyclic Example (`numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]`)

Edges: `0 -> 1`, `0 -> 2`, `1 -> 3`, `2 -> 3`.
Initial `indegree`: `[0, 1, 1, 2]`.

| Step | Popped `node` | `count` | Neighbors updated (`indegree`) | Queue `q` after step |
| :---: | :---: | :---: | :--- | :--- |
| Init | — | `0` | — | `[0]` |
| 1 | `0` | `1` | `1 -> 0` (push), `2 -> 0` (push) | `[1, 2]` |
| 2 | `1` | `2` | `3 -> 1` | `[2]` |
| 3 | `2` | `3` | `3 -> 0` (push) | `[3]` |
| 4 | `3` | `4` | none | `[]` |

`count == 4 == numCourses` -> returns **`true`**.

### Trace 2 — Cycle Example (`numCourses = 2, prerequisites = [[1,0],[0,1]]`)

Edges: `0 -> 1`, `1 -> 0`.
Initial `indegree`: `[1, 1]`.

| Step | Queue `q` | `count` | Why it stops |
| :---: | :---: | :---: | :--- |
| Init | `[]` | `0` | No node has `indegree == 0` |

Loop runs 0 times. `count (0) != numCourses (2)` -> returns **`false`**.

## G. Visual Explanation

```mermaid
flowchart LR
    C0["Course 0 (indegree: 0)"] --> C1["Course 1 (indegree: 1)"]
    C0 --> C2["Course 2 (indegree: 1)"]
    C1 --> C3["Course 3 (indegree: 2)"]
    C2 --> C3
    subgraph Cycle["Example 2: Cycle (blocked)"]
        X0["0 (indegree: 1)"] --> X1["1 (indegree: 1)"]
        X1 --> X0
    end
```

Kahn's algorithm peels off nodes with zero remaining prerequisites (like Course `0`), decrementing their neighbors' indegrees until nothing remains with `indegree == 0`. In a cycle, every node waits forever for another node, so `count < numCourses`.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 207. Course Schedule
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Kahn's algorithm BFS topological sort detecting cycles
 * Time Complexity: O(V + E)
 * Space Complexity: O(V + E)
 * Link: https://leetcode.com/problems/course-schedule/
 */

class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> indegree(numCourses, 0);

        for (auto& p : prerequisites) {
            adj[p[1]].push_back(p[0]);
            indegree[p[0]]++;
        }

        queue<int> q;

        for (int i = 0; i < numCourses; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        int count = 0;

        while (!q.empty()) {
            int node = q.front();
            q.pop();
            count++;

            for (int next : adj[node]) {
                indegree[next]--;

                if (indegree[next] == 0)
                    q.push(next);
            }
        }

        return count == numCourses;
    }
};
```

### Code Breakdown

- **Edge direction:** `adj[p[1]].push_back(p[0])` creates edge `prereq -> course`, and `indegree[p[0]]++` counts how many prerequisites `course` still requires.
- **Seed queue:** Courses with `indegree[i] == 0` have no prerequisites and are immediately unlocked.
- **Peeling loop:** Each popped course increments `count` and unlocks its dependents by decrementing their `indegree`. Only courses hitting `0` are enqueued, so each course enters `q` at most once.
- **Cycle check:** `return count == numCourses;` is `true` iff every single course was processed.

## I. Complexity Analysis

Let `V = numCourses` and `E = prerequisites.length`.

- **Time Complexity:** `O(V + E)`.
  - *Why:* Building the graph takes `O(V + E)`, initializing the queue takes `O(V)`, and each vertex and edge is processed at most once in the BFS loop.
- **Space Complexity:** `O(V + E)`.
  - *Why:* `adj` stores `E` edges across `V` lists, while `indegree` and `q` use `O(V)` space.

## J. Key Learnings

- **Main DSA concept:** **Cycle detection in a directed graph** using **Kahn's Algorithm (BFS Topological Sort)**.
- **Key observation:** In a DAG, there is always at least one node with `indegree == 0` remaining. Getting stuck before visiting all `V` nodes proves a cycle exists.
- **Common mistakes:**
  - Reversing the edge direction (`p[0] -> p[1]` works for *existence* of a cycle here too, but breaks ordering in *Course Schedule II* — always build `prereq -> course` consistently!).
  - Using a simple `visited` set without checking indegree/recursion-stack state (misses cycles in directed graphs).
- **When to reuse this pattern:** Scheduling with dependencies, build systems, spreadsheet cell evaluation, determining task ordering.
- **Similar problems:**
  - [Course Schedule II](https://leetcode.com/problems/course-schedule-ii/) (Medium)
  - [Graph Valid Tree](https://leetcode.com/problems/graph-valid-tree/) (Medium)
  - [Minimum Height Trees](https://leetcode.com/problems/minimum-height-trees/) (Medium)
  - [Course Schedule III](https://leetcode.com/problems/course-schedule-iii/) (Hard)
