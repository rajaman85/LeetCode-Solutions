# 2076. Process Restricted Friend Requests

## A. Problem Overview

- **Problem:** 2076. Process Restricted Friend Requests
- **Difficulty:** Hard
- **Topics / Patterns:** Union-Find (DSU), Graph Theory
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/process-restricted-friend-requests/](https://leetcode.com/problems/process-restricted-friend-requests/)
- **Solution File:** [2076-process-restricted-friend-requests.cpp](./2076-process-restricted-friend-requests.cpp)

## B. Understand the Problem

- We have `n` people (`0` to `n - 1`), initially with no friendships.
- `restrictions` contains pairs `[xi, yi]` who can **never** become friends — neither directly nor indirectly through a chain of friends.
- `requests` arrive in order. A request `[uj, vj]` succeeds (`true`) if merging their friend groups does not indirectly connect any restricted pair; if it succeeds, they become friends for all later requests.
- If `uj` and `vj` are already in the same friend group, the request succeeds (`true`).

## C. Examples

- **Example 1:** `n = 3, restrictions = [[0,1]], requests = [[0,2],[2,1]]` → **`[true, false]`**
  - `[0,2]`: merges `{0}` and `{2}` — does not connect `0` and `1`.
  - `[2,1]`: would merge `{0,2}` and `{1}`, indirectly linking restricted pair `(0, 1)`.
- **Example 2:** `n = 3, restrictions = [[0,1]], requests = [[1,2],[0,2]]` → **`[true, false]`**
- **Example 3:** `n = 5, restrictions = [[0,1],[1,2],[2,3]], requests = [[0,4],[1,2],[3,1],[3,4]]` → **`[true, false, true, false]`**
  - `[0,4]` merges `{0,4}`. `[1,2]` violates `(1,2)`. `[3,1]` merges `{3,1}` safely! `[3,4]` would merge `{3,1}` with `{0,4}`, linking `(0,1)`.

Constraints: `2 <= n <= 1000`, `0 <= restrictions.length <= 1000`, `1 <= requests.length <= 1000`.

## D. Brute Force Approach

After tentatively adding each edge, running BFS/DFS over the entire graph for every restriction pair would take `O(q * r * (n + q))`, which is too slow for `1000` requests and `1000` restrictions.

## E. Optimized Approach

Use **Disjoint Set Union (Union-Find)** with path compression and union by size:
- Think of merging component `u = find(req[0])` and component `v = find(req[1])`.
- Merging `{u}` and `{v}` would connect a restricted pair `(r[0], r[1])` **if and only if** one endpoint currently lives in `u` and the other lives in `v`:
  `(find(r[0]) == u && find(r[1]) == v) || (find(r[0]) == v && find(r[1]) == u)`.
- Check every restriction *before* calling `unite(u, v)`. If none conflict, commit the union and push `true`; otherwise leave the DSU unchanged and push `false`.

## F. Step-by-Step Dry Run

`n = 5, restrictions = [[0,1],[1,2],[2,3]], requests = [[0,4],[1,2],[3,1],[3,4]]`

| Request | `(u, v)` Roots | Restriction Check | Valid? | Components After |
| :---: | :---: | :--- | :---: | :--- |
| `[0, 4]` | `(0, 4)` | No pair spans `{0}` and `{4}` | `true` | `{0,4}, {1}, {2}, {3}` |
| `[1, 2]` | `(1, 2)` | Conflict with `[1, 2]` | `false` | `{0,4}, {1}, {2}, {3}` |
| `[3, 1]` | `(3, 1)` | No pair spans `{3}` and `{1}` | `true` | `{0,4}, {1,3}, {2}` |
| `[3, 4]` | `(1, 0)` | Conflict with `[0, 1]` (`a=0, b=1`) | `false` | `{0,4}, {1,3}, {2}` |

**Output:** `[true, false, true, false]`

## G. Visual Explanation

```mermaid
flowchart TD
    A["For each request [req0, req1]"] --> B["u = find(req0), v = find(req1)"]
    B --> C["Check each restriction [r0, r1]"]
    C --> D{"a=find(r0), b=find(r1) spans (u,v)?"}
    D -- Yes --> E["valid = false, break"]
    D -- No --> F["Continue checking restrictions"]
    E --> G["ans.push_back(valid)"]
    F --> G
    G --> H{"valid?"}
    H -- Yes --> I["unite(u, v)"]
    H -- No --> J["Skip merge"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                               vector<vector<int>>& requests) {
        parent.resize(n);
        sz.assign(n, 1);

        iota(parent.begin(), parent.end(), 0);

        vector<bool> ans;

        for (auto& req : requests) {
            int u = find(req[0]);
            int v = find(req[1]);

            bool valid = true;

            for (auto& r : restrictions) {
                int a = find(r[0]);
                int b = find(r[1]);

                if ((a == u && b == v) || (a == v && b == u)) {
                    valid = false;
                    break;
                }
            }

            ans.push_back(valid);

            if (valid)
                unite(u, v);
        }

        return ans;
    }
};
```

- Calling `unite(u, v)` *after* verifying all restrictions guarantees invalid requests never mutate the graph.
- Already-connected requests (`u == v`) pass automatically unless a pre-existing restriction was violated (impossible by induction).

## I. Complexity Analysis

- **Time Complexity:** `O(q * r * alpha(n))` (`q` requests, `r` restrictions, `alpha` = inverse Ackermann function).
- **Space Complexity:** `O(n)` for `parent` and `sz` (excluding output `ans`).

## J. Key Learnings

- **Main Concept:** Speculative Union-Find conflict checking without rolling back merges.
- **Common Mistake:** Forgetting the symmetric check `(a == v && b == u)` — restrictions and friendships are undirected!
- **Reuse:** Dynamic connectivity with forbidden pairs, **684. Redundant Connection**, **1202. Smallest String With Swaps**.
