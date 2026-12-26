# 1203. Sort Items by Groups Respecting Dependencies

## A. Problem Overview

- **Problem #:** 1203
- **Title:** Sort Items by Groups Respecting Dependencies
- **Difficulty:** Hard
- **Topics & Patterns:** Depth-First Search, Breadth-First Search, Graph Theory, Topological Sort (Two-level Kahn's Algorithm), Directed Acyclic Graph
- **LeetCode URL:** [https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/](https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/)
- **C++ Solution:** [1203-sort-items-by-groups-respecting-dependencies.cpp](./1203-sort-items-by-groups-respecting-dependencies.cpp)

---

## B. Understand the Problem

- **What is given?**
  - `n` items (`0` to `n - 1`) and `m` groups (`0` to `m - 1`).
  - `group[i]` tells which group item `i` belongs to, or `-1` if it belongs to **no group**.
  - `beforeItems[i]` lists all items that must appear **before** item `i` in the output.
- **What conditions must the output satisfy?**
  1. **Contiguity:** All items in the same group (except `-1` items) must sit next to each other.
  2. **Ordering:** For every `j` in `beforeItems[i]`, item `j` must appear to the left of item `i`.
- **Expected output:**
  - Any valid ordering of all `n` items, or an empty array `[]` if no valid ordering exists (cycle in item or group dependencies).

---

## C. Examples

### Example 1
```text
Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3,6],[],[],[]]
Output: [6,3,4,1,5,2,0,7]
```
**Explanation:** Group `0` contains `{3, 4, 6}` (with `6 -> 3 -> 4`), group `1` contains `{2, 5}` (with `5 -> 2`), and items `0, 1, 7` are ungrouped. Item `6` (group `0`) must precede item `1`, so group `0` must come before item `1`'s group. Any ordering keeping each group contiguous and obeying all arrows is valid.

### Example 2
```text
Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3],[],[4],[]]
Output: []
```
**Explanation:** This is the same as Example 1 except that `4` needs to be before `6` in the sorted list. That creates a cycle `6 -> 3 -> 4 -> 6` inside group `0`, so no valid ordering exists.

### Constraints
- `1 <= m <= n <= 3 * 10^(4)`
- `group.length == beforeItems.length == n`
- `-1 <= group[i] <= m - 1`
- `0 <= beforeItems[i].length <= n - 1`
- `0 <= beforeItems[i][j] <= n - 1`
- `i != beforeItems[i][j]`
- `beforeItems[i]` does not contain duplicates elements.

---

## D. Brute Force Approach

1. Generate all permutations of the `n` items (or backtrack choosing valid next items).
2. At each step, verify that every prerequisite in `beforeItems` has been placed and that once you leave a group, you never re-enter it.

- **Time Complexity:** `O(n! * (n + E))` in the worst case.
- **Space Complexity:** `O(n)` recursion depth.
- **Why optimization is needed:** With `n <= 3 * 10^4`, backtracking explodes astronomically. Separating group ordering from item ordering reduces this cleanly to linear-time topological sorting.

---

## E. Optimized Approach

- **Main observation:** There are **two nested ordering problems**:
  1. In what order should the **groups** appear? (Inter-group dependencies)
  2. In what order should the **items inside each group** appear? (Intra-group dependencies)
- **Crucial trick for ungrouped items (`group[i] == -1`):**
  - If we left them all in group `-1`, they'd be forced to sit together!
  - Instead, assign **each ungrouped item its own unique virtual group ID** (`m++`). Now every item belongs to a real group, and single-item groups can sit anywhere they need to!
- **Building the two DAGs:**
  - For each dependency `j -> i` (`j` in `beforeItems[i]`):
    - If `group[i] == group[j]`: add intra-group edge `j -> i` to `itemAdj`.
    - Else (`group[i] != group[j]`): add inter-group edge `group[j] -> group[i]` to `groupAdj`.
  - Using `unordered_set<int>` prevents double-counting duplicate group edges (e.g., if two items in group A both precede items in group B), keeping `groupIn` accurate.
- **Reassembling the answer:**
  1. Run Kahn's `topoSort` on both `itemAdj` and `groupAdj`. If either returns empty (cycle detected!), return `{}`.
  2. Bucket items by their group in the order they appear in `itemOrder`.
  3. Concatenate buckets in the order of `groupOrder`.
- **Minor implementation notes:**
  - `itemAdj` only receives unique pairs because `beforeItems[i]` has no duplicates, so only `groupAdj` strictly needs deduplication (`unordered_set`).
  - With `unordered_set`, complexity is **expected** `O(V + E)` (where `V = n + m'` and `m' <= n + m <= 2n`).

---

## F. Step-by-Step Dry Run

Tracing **Example 1**: `n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3,6],[],[],[]]`

**Step 1 — Assign virtual group IDs:**
- Item `0`: `-1 -> 2`; Item `1`: `-1 -> 3`; Item `7`: `-1 -> 4`.
- Updated `group = [2, 3, 1, 0, 0, 1, 0, 4]`, total groups `m = 5`.

**Step 2 — Split edges:**
| Dependency `j -> i` | `group[j]`, `group[i]` | Target Graph |
| :---: | :---: | :--- |
| `6 -> 1` | `0`, `3` | `groupAdj[0]` adds `3` (`groupIn[3] = 1`) |
| `5 -> 2` | `1`, `1` | `itemAdj[5]` adds `2` (`itemIn[2] = 1`) |
| `6 -> 3` | `0`, `0` | `itemAdj[6]` adds `3` (`itemIn[3] = 1`) |
| `3 -> 4` | `0`, `0` | `itemAdj[3]` adds `4` (`itemIn[4] = 1`) |
| `6 -> 4` | `0`, `0` | `itemAdj[6]` adds `4` (`itemIn[4] = 2`) |

**Step 3 — Kahn's Topological Sorts:**
- **`itemAdj`:** Initial queue (`itemIn == 0`): `[0, 1, 5, 6, 7]`
  - Pop `0, 1` → output `[0, 1]`
  - Pop `5` → `itemIn[2]` hits `0` (push `2`) → output `[0, 1, 5]`
  - Pop `6` → `itemIn[3]` hits `0` (push `3`), `itemIn[4]` drops to `1` → output `[0, 1, 5, 6]`
  - Pop `7, 2` → output `[0, 1, 5, 6, 7, 2]`
  - Pop `3` → `itemIn[4]` hits `0` (push `4`) → output `[0, 1, 5, 6, 7, 2, 3]`
  - Pop `4` → **`itemOrder = [0, 1, 5, 6, 7, 2, 3, 4]`**
- **`groupAdj`:** Initial queue (`groupIn == 0`): `[0, 1, 2, 4]`
  - Pop `0` → `groupIn[3]` hits `0` (push `3`)
  - Pop `1, 2, 4, 3` → **`groupOrder = [0, 1, 2, 4, 3]`**

**Step 4 — Bucket by `itemOrder`, emit by `groupOrder`:**
- `items[0] = [6, 3, 4]`, `items[1] = [5, 2]`, `items[2] = [0]`, `items[3] = [1]`, `items[4] = [7]`.
- Emit `[0, 1, 2, 4, 3]` → **`[6, 3, 4, 5, 2, 0, 7, 1]`** (valid solution!).

---

## G. Visual Explanation

```mermaid
flowchart TD
    subgraph G0["Group 0"]
        I6["6"] --> I3["3"]
        I3 --> I4["4"]
        I6 --> I4
    end
    subgraph G1["Group 1"]
        I5["5"] --> I2["2"]
    end
    subgraph G3["Group 3 (item 1)"]
        I1["1"]
    end
    subgraph G2["Group 2 (item 0)"]
        I0["0"]
    end
    subgraph G4["Group 4 (item 7)"]
        I7["7"]
    end
    I6 -->|"group edge: 0 -> 3"| I1
```

Separating intra-group edges from inter-group edges lets Kahn's algorithm independently sort **within** each box and **between** the boxes, then glue them together.

---

## H. C++ Solution

```cpp
/*
 * Problem: 1203. Sort Items by Groups Respecting Dependencies
 * Difficulty: Hard
 * Primary Topic: Graphs
 * Approach: Two-level Kahn's topological sort for groups and items
 * Time Complexity: O(V + E)
 * Space Complexity: O(V + E)
 * Link: https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/
 */

class Solution {
public:
    vector<int> topoSort(vector<unordered_set<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        vector<int> ans;

        for (int i = 0; i < adj.size(); i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            ans.push_back(u);

            for (int v : adj[u]) {
                indegree[v]--;

                if (indegree[v] == 0)
                    q.push(v);
            }
        }

        if (ans.size() != adj.size())
            return {};

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<unordered_set<int>> itemAdj(n), groupAdj(m);
        vector<int> itemIn(n, 0), groupIn(m, 0);

        for (int i = 0; i < n; i++) {
            for (int j : beforeItems[i]) {
                if (group[i] == group[j]) {
                    if (itemAdj[j].insert(i).second)
                        itemIn[i]++;
                }
                else {
                    if (groupAdj[group[j]].insert(group[i]).second)
                        groupIn[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topoSort(itemAdj, itemIn);
        vector<int> groupOrder = topoSort(groupAdj, groupIn);

        if (itemOrder.empty() || groupOrder.empty())
            return {};

        vector<vector<int>> items(m);

        for (int i : itemOrder)
            items[group[i]].push_back(i);

        vector<int> ans;

        for (int g : groupOrder) {
            for (int i : items[g])
                ans.push_back(i);
        }

        return ans;
    }
};
```

### Key Line Explanations
- `if (group[i] == -1) group[i] = m++;` — Gives every ungrouped item its own unique group ID so they aren't forced to be adjacent.
- `if (groupAdj[group[j]].insert(group[i]).second) groupIn[group[i]]++;` — Only increments `groupIn` when the inter-group edge is genuinely new (prevents duplicate-edge bugs).
- `if (ans.size() != adj.size()) return {};` — Detects a cycle at either the item level or the group level.
- `for (int i : itemOrder) items[group[i]].push_back(i);` — Distributes items into their group buckets while preserving valid intra-group order.
- `for (int g : groupOrder)` — Outputs buckets in valid inter-group topological order. (Empty groups naturally emit nothing.)

---

## I. Complexity Analysis

- **Time Complexity:** Expected `O(n + m + E)`, where `E` is the total number of entries in `beforeItems` (since total virtual groups `m' <= m + n <= 2n`, this simplifies to expected `O(V + E)`). Using `unordered_set` gives `O(1)` average insert; note that adversarial hash collisions could theoretically worsen set operations.
- **Space Complexity:** `O(n + m + E)` for the two adjacency sets, in-degree arrays, buckets, and output vectors.

---

## J. Key Learnings

- **Main DSA concept:** Multi-level (hierarchical) topological sorting with Kahn's algorithm.
- **Key observation:** Assign unique dummy group IDs to ungrouped items (`-1`) so every node obeys a single uniform group model, then solve intra-group and inter-group DAGs separately.
- **Common mistakes:**
  - Leaving all `-1` items in the same group (wrongly forces ungrouped items together!).
  - Double-counting duplicate edges between the same pair of groups when incrementing `groupIn`.
  - Checking for cycles only among items while forgetting a **cross-group cycle** (e.g., `A1 -> B1` and `B2 -> A2` has no item cycle, yet no valid group ordering exists!).
- **When to reuse this pattern:** Scheduling tasks that must satisfy *both* precedence constraints and contiguous clustering/batching rules.
- **Similar problems:**
  - Course Schedule II (210)
  - [Find Eventual Safe States](https://leetcode.com/problems/find-eventual-safe-states/) (Medium)
  - [Build a Matrix With Conditions](https://leetcode.com/problems/build-a-matrix-with-conditions/) (Hard)
