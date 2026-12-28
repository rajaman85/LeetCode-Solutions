# 3310. Remove Methods From Project

## A. Problem Overview

- **Problem:** 3310. Remove Methods From Project
- **Difficulty:** Medium
- **Topics / Patterns:** BFS / DFS, Graph Theory
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/remove-methods-from-project/](https://leetcode.com/problems/remove-methods-from-project/)
- **Solution File:** [3310-remove-methods-from-project.cpp](./3310-remove-methods-from-project.cpp)

## B. Understand the Problem

We have `n` methods (`0..n-1`) and directed call edges `[a, b]` (`a` invokes `b`). Method `k` has a bug, so `k` and every method reachable from `k` are **suspicious**.
- We can remove **all** suspicious methods *only if* no non-suspicious method invokes any suspicious method.
- Otherwise, we cannot remove any method and must return `[0, 1, ..., n - 1]`.

## C. Examples

- **Example 1:** `n = 4, k = 1, invocations = [[1,2],[0,1],[3,2]]` → `[0,1,2,3]` (suspicious `{1,2}` are called by `0` and `3`).
- **Example 2:** `n = 5, k = 0, invocations = [[1,2],[0,2],[0,1],[3,4]]` → `[3,4]` (suspicious `{0,1,2}` have no external callers).
- **Example 3:** `n = 3, k = 2, invocations = [[1,2],[0,1],[2,0]]` → `[]` (all 3 are suspicious).

## D. Brute Force Approach

The problem directly maps to a single graph reachability traversal plus one edge check — already optimal `O(n + m)`.

## E. Optimized Approach

1. Run **BFS** from `k` on directed edges `adj[a].push_back(b)` to mark every reachable node in `suspicious[]`.
2. Scan every invocation edge `[a, b]`. If `!suspicious[a] && suspicious[b]`, an outside method depends on a suspicious one — return all `0..n-1`.
3. Otherwise return all indices `i` with `!suspicious[i]`.

## F. Step-by-Step Dry Run

`n = 5, k = 0, invocations = [[1,2],[0,2],[0,1],[3,4]]`:
- BFS from `0`: marks `0, 2, 1` as `suspicious`.
- Check edges: `[1,2]` (T→T), `[0,2]` (T→T), `[0,1]` (T→T), `[3,4]` (F→F). None is `F -> T`!
- Remaining non-suspicious nodes: **`[3, 4]`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Build directed graph adj[a].push_back(b)"] --> B["BFS from k marking suspicious[u] = true"]
    B --> C["Scan all edges [a, b]"]
    C --> D{"Any edge with !suspicious[a] && suspicious[b]?"}
    D -- Yes --> E["Return [0, 1, ..., n - 1]"]
    D -- No --> F["Return all i with !suspicious[i]"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    vector<int> remainingMethods(int n, int k, vector<vector<int>>& invocations) {
        vector<vector<int>> adj(n);

        for (auto& e : invocations) {
            adj[e[0]].push_back(e[1]);
        }

        vector<bool> suspicious(n, false);
        queue<int> q;

        q.push(k);
        suspicious[k] = true;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : adj[u]) {
                if (!suspicious[v]) {
                    suspicious[v] = true;
                    q.push(v);
                }
            }
        }

        for (auto& e : invocations) {
            if (!suspicious[e[0]] && suspicious[e[1]]) {
                vector<int> ans(n);
                iota(ans.begin(), ans.end(), 0);
                return ans;
            }
        }

        vector<int> ans;

        for (int i = 0; i < n; i++) {
            if (!suspicious[i]) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};
```

## I. Complexity Analysis

- **Time Complexity:** `O(n + m)` where `m = invocations.size()`.
- **Space Complexity:** `O(n + m)` for `adj`, `suspicious`, and BFS queue.

## J. Key Learnings

- **Main Concept:** Forward reachability + boundary edge validation on directed graphs.
- **Common Mistake:** Checking `suspicious[a] && !suspicious[b]` (suspicious calling clean is allowed!).
