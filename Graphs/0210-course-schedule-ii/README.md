# 210. Course Schedule II

## A. Problem Overview

- **Problem #:** 210
- **Title:** Course Schedule II
- **Difficulty:** Medium
- **Topics & Patterns:** Depth-First Search (DFS), Breadth-First Search (BFS), Graph Theory, Topological Sort, Kahn's Algorithm
- **LeetCode URL:** [https://leetcode.com/problems/course-schedule-ii/](https://leetcode.com/problems/course-schedule-ii/)
- **C++ Solution:** [0210-course-schedule-ii.cpp](./0210-course-schedule-ii.cpp)

## B. Understand the Problem

- **What is given?**
  - `numCourses` courses numbered `0` through `numCourses - 1`.
  - A list `prerequisites` where `[ai, bi]` means course `bi` must be completed **before** course `ai`.
- **What do we need to find?**
  - **One valid ordering** of all courses that respects every prerequisite constraint.
- **Conditions:**
  - If multiple valid orderings exist, return any one of them.
  - If it is impossible to finish all courses (due to a cycle), return an empty array `{}`.
- **Expected output:**
  - A `vector<int>` of length `numCourses` giving a valid topological order, or `{}`.

## C. Examples

### Example 1

```
Input: numCourses = 2, prerequisites = [[1,0]]
Output: [0,1]
Explanation: There are a total of 2 courses to take. To take course 1 you should have finished course 0. So the correct course order is [0,1].
```

Course `0` has no prerequisites, so it goes first and unlocks course `1`.

### Example 2

```
Input: numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]
Output: [0,2,1,3]
Explanation: There are a total of 4 courses to take. To take course 3 you should have finished both courses 1 and 2. Both courses 1 and 2 should be taken after you finished course 0.
So one correct course order is [0,1,2,3]. Another correct ordering is [0,2,1,3].
```

Once `0` is finished, both `1` and `2` are unlocked in parallel; `3` waits until both `1` and `2` are complete.

### Example 3

```
Input: numCourses = 1, prerequisites = []
Output: [0]
```

One course with no prerequisites yields `[0]`.

### Constraints

- `1 <= numCourses <= 2000`
- `0 <= prerequisites.length <= numCourses * (numCourses - 1)`
- `prerequisites[i].length == 2`
- `0 <= ai, bi < numCourses`
- `ai != bi`
- All the pairs `[ai, bi]` are distinct.

## D. Brute Force Approach

1. Generate all `numCourses!` permutations of `[0, 1, ..., numCourses - 1]`.
2. For each permutation, verify that for every pair `[a, b]`, index of `b` precedes index of `a`.

- **Time Complexity:** `O(V! * E)`.
- **Space Complexity:** `O(V)`.
- **Why optimization is needed:** Completely infeasible for `V = 2000`. Kahn's algorithm builds a valid ordering directly in linear `O(V + E)` time while detecting cycles automatically.

## E. Optimized Approach

- **Main observation:** This is the direct extension of *Course Schedule (207)*. Instead of merely counting how many courses Kahn's algorithm pops, we **record each popped course** into `ans`.
- **Step-by-step logic:**
  1. For each `[a, b]`, add directed edge `b -> a` to `adj` and increment `indegree[a]`.
  2. Push every course with `indegree == 0` into queue `q`.
  3. While `q` is non-empty, pop `node`, append `node` to `ans`, and decrement `indegree[next]` for each neighbor `next`. Whenever `indegree[next]` hits `0`, push `next` into `q`.
  4. If `ans.size() != numCourses`, a cycle blocked the remaining courses -> return `{}`; otherwise return `ans`.
- **Data structures:** Adjacency list `adj`, `indegree` array, BFS queue `q`, result vector `ans`.
- **Why it works:** A node is only appended to `ans` once all of its incoming prerequisites have already been popped and appended earlier in `ans`, guaranteeing every prerequisite edge points strictly left-to-right.
- **Alternative approach:** **DFS post-order topological sort** (push each node after finishing all its outgoing neighbors, track 3 colors for cycle detection, then reverse the list) also runs in `O(V + E)`.

## F. Step-by-Step Dry Run

Input: `numCourses = 4`, `prerequisites = [[1,0],[2,0],[3,1],[3,2]]`

Edges: `0 -> 1`, `0 -> 2`, `1 -> 3`, `2 -> 3`.
Initial `indegree`: `[0, 1, 1, 2]`.

| Step | Popped `node` | `ans` | Neighbor `indegree` updates | `indegree` array | Queue `q` after step |
| :---: | :---: | :--- | :--- | :--- | :--- |
| Init | — | `[]` | — | `[0, 1, 1, 2]` | `[0]` |
| 1 | `0` | `[0]` | `1: 1->0` (push), `2: 1->0` (push) | `[0, 0, 0, 2]` | `[1, 2]` |
| 2 | `1` | `[0, 1]` | `3: 2->1` | `[0, 0, 0, 1]` | `[2]` |
| 3 | `2` | `[0, 1, 2]` | `3: 1->0` (push) | `[0, 0, 0, 0]` | `[3]` |
| 4 | `3` | `[0, 1, 2, 3]` | none | `[0, 0, 0, 0]` | `[]` |

`ans.size() == 4 == numCourses` -> returns **`[0, 1, 2, 3]`** (note: `[0, 2, 1, 3]` is also a valid answer accepted by the judge).

## G. Visual Explanation

```mermaid
flowchart LR
    C0["0 (pop #1)"] --> C1["1 (pop #2)"]
    C0 --> C2["2 (pop #3)"]
    C1 --> C3["3 (pop #4)"]
    C2 --> C3
```

Because `0` starts with `indegree = 0`, it is output first and unlocks both `1` and `2`. Only after **both** `1` and `2` are popped does `3`'s `indegree` fall from `2 -> 1 -> 0`, placing `3` last in `ans`.

## H. C++ Solution

```cpp
/*
 * Problem: 210. Course Schedule II
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Kahn's algorithm BFS topological sort returning ordering
 * Time Complexity: O(V + E)
 * Space Complexity: O(V + E)
 * Link: https://leetcode.com/problems/course-schedule-ii/
 */

class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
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

        vector<int> ans;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            ans.push_back(node);

            for (int next : adj[node]) {
                indegree[next]--;

                if (indegree[next] == 0)
                    q.push(next);
            }
        }

        if (ans.size() != numCourses)
            return {};

        return ans;
    }
};
```

### Code Breakdown

- **Graph construction:** `adj[p[1]].push_back(p[0])` creates edge `prereq -> dependent`, and `indegree[p[0]]++` counts remaining prerequisites.
- **Initial ready queue:** Adds all zero-indegree starting courses.
- **Recording order:** Each dequeued `node` is pushed directly onto `ans` — its prerequisites have all been processed previously.
- **Cycle guard:** `if (ans.size() != numCourses) return {};` returns an empty vector if any cycle prevented completion. (Minor style note: `ans.size()` is `size_t` while `numCourses` is `int`; safe here since `numCourses >= 1`.)

## I. Complexity Analysis

Let `V = numCourses` and `E = prerequisites.length`.

- **Time Complexity:** `O(V + E)`.
  - *Why:* Building `adj` and `indegree` takes `O(V + E)`, and each node and edge is visited at most once during the BFS loop.
- **Space Complexity:** `O(V + E)`.
  - *Why:* `adj` stores `E` directed edges across `V` vertices; `indegree`, `q`, and `ans` each require `O(V)` space.

## J. Key Learnings

- **Main DSA concept:** **Topological Sorting** via **Kahn's Algorithm (BFS)**.
- **Key observation:** Changing *Course Schedule (207)* from `count++` to `ans.push_back(node)` produces a valid topological ordering with zero extra asymptotic cost.
- **Common mistakes:**
  - Building edges backward (`p[0] -> p[1]`), which yields the *reverse* of a valid order.
  - Forgetting to return `{}` when `ans.size() != numCourses` (returning a partial list when a cycle exists).
  - Forgetting that isolated courses with no prerequisites must still be seeded into `q` (handled by looping `0..numCourses-1`).
- **When to reuse this pattern:** Generating execution plans, dependency resolution, package installation orders, or checking DAG feasibility.
- **Similar problems:**
  - [Course Schedule](https://leetcode.com/problems/course-schedule/) (Medium)
  - [Alien Dictionary](https://leetcode.com/problems/alien-dictionary/) (Hard)
  - [Minimum Height Trees](https://leetcode.com/problems/minimum-height-trees/) (Medium)
  - [Sequence Reconstruction](https://leetcode.com/problems/sequence-reconstruction/) (Medium)
