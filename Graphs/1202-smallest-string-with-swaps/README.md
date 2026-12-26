# 1202. Smallest String With Swaps

## A. Problem Overview

- **Problem #:** 1202
- **Title:** Smallest String With Swaps
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Hash Table, String, Depth-First Search, Breadth-First Search, Union-Find (DSU), Sorting
- **LeetCode URL:** [https://leetcode.com/problems/smallest-string-with-swaps/](https://leetcode.com/problems/smallest-string-with-swaps/)
- **C++ Solution:** [1202-smallest-string-with-swaps.cpp](./1202-smallest-string-with-swaps.cpp)

---

## B. Understand the Problem

- **What is given?**
  - A lowercase English string `s` of length `n`.
  - A list of allowed index swap pairs `pairs`, where `[a, b]` means you may swap `s[a]` and `s[b]` **any number of times**.
- **Key insight about "any number of times":**
  - If you can swap `(a, b)` and `(b, c)`, then you can freely swap between `a`, `b`, and `c` — chaining swaps lets you achieve **any permutation** of characters within that connected group!
- **What do we need to find?**
  - The lexicographically (alphabetically) smallest string obtainable using the allowed swaps.
- **Expected output:**
  - The resulting string of length `n`.

---

## C. Examples

### Example 1
```text
Input: s = "dcab", pairs = [[0,3],[1,2]]
Output: "bacd"
```
**Explanation:** Swap `s[0]` and `s[3]` to get `"bcad"`, then swap `s[1]` and `s[2]` to get `"bacd"`.

### Example 2
```text
Input: s = "dcab", pairs = [[0,3],[1,2],[0,2]]
Output: "abcd"
```
**Explanation:** Swap `s[0]` and `s[3]` → `"bcad"`; swap `s[0]` and `s[2]` → `"acbd"`; swap `s[1]` and `s[2]` → `"abcd"`. Because all four indices are connected transitively, the entire string can be sorted.

### Example 3
```text
Input: s = "cba", pairs = [[0,1],[1,2]]
Output: "abc"
```
**Explanation:** Swap `s[0]` and `s[1]` → `"bca"`; swap `s[1]` and `s[2]` → `"bac"`; swap `s[0]` and `s[1]` → `"abc"`.

### Constraints
- `1 <= s.length <= 10^5`
- `0 <= pairs.length <= 10^5`
- `0 <= pairs[i][0], pairs[i][1] < s.length`
- `s` only contains lower case English letters.

---

## D. Brute Force Approach

1. Treat each reachable string state as a graph node, with edges formed by applying each swap pair in `pairs`.
2. Run BFS/DFS over generated strings, tracking every visited string in a hash set.
3. Return the lexicographically smallest string seen.

- **Time Complexity:** `O(n! * p)` in the worst case (when all indices are connected, every permutation is reachable).
- **Space Complexity:** `O(n! * n)` to store visited strings.
- **Why optimization is needed:** Even for `n = 15`, `15!` exceeds a trillion states. Instead of simulating swaps step by step, recognize what swaps *allow* globally.

---

## E. Optimized Approach

- **Main observation:** Swapping is transitive! Model the indices `0..n-1` as vertices of an undirected graph and each pair `[a, b]` as an edge. Every **connected component** can rearrange its own characters into **any** order — and to minimize the whole string lexicographically, each component should simply place its sorted characters back into its sorted indices.
- **Data structures:**
  - **Disjoint Set Union (Union-Find)** with path compression (`find`) and union by size (`sz`) to merge connected index pairs quickly.
  - **`unordered_map<int, vector<int>> groups`** to collect all indices belonging to the same component root.
- **Step-by-step plan:**
  1. Initialize `n` singleton sets (`parent[i] = i`, `sz[i] = 1`).
  2. Call `unite(p[0], p[1])` for every pair in `pairs`.
  3. Group every index `i` (`0..n-1`) by `find(i)`.
  4. For each group, gather its characters, sort indices and characters ascending, and write them back into `s`.
- **Minor implementation notes:**
  - Because `i` is pushed from `0` to `n - 1`, `indices` inside each group is already sorted ascending — so `sort(indices.begin(), indices.end())` is harmlessly redundant.
  - Copying `vector<int> indices = g.second;` makes an extra copy that could instead be a reference (`auto& indices`).
  - Since `s` contains only 26 lowercase letters, counting sort per group could reduce sorting from `O(n log n)` to `O(n)` overall.

---

## F. Step-by-Step Dry Run

### Trace A — Example 1: `s = "dcab"`, `pairs = [[0,3], [1,2]]`

Initial: `parent = [0, 1, 2, 3]`, `sz = [1, 1, 1, 1]`

| Operation | `find(a), find(b)` | Action | `parent` | `sz` |
| :--- | :---: | :--- | :--- | :--- |
| `unite(0, 3)` | `0, 3` | Attach `3` under `0` | `[0, 1, 2, 0]` | `[2, 1, 1, 1]` |
| `unite(1, 2)` | `1, 2` | Attach `2` under `1` | `[0, 1, 1, 0]` | `[2, 2, 1, 1]` |

Grouping & rebuilding:
| Root | Indices | Original Chars | Sorted Chars | Writes to `s` |
| :---: | :---: | :---: | :---: | :--- |
| `0` | `[0, 3]` | `"db"` | `"bd"` | `s[0]='b', s[3]='d'` |
| `1` | `[1, 2]` | `"ca"` | `"ac"` | `s[1]='a', s[2]='c'` |

Final string: **`"bacd"`**.

### Trace B — Example 2: `s = "dcab"`, `pairs = [[0,3], [1,2], [0,2]]`
After the first two unions above, `unite(0, 2)` finds `find(0) = 0` and `find(2) = 1`. Since `sz[0] == sz[1] == 2`, it sets `parent[1] = 0`, `sz[0] = 4`. Now all indices `[0, 1, 2, 3]` share root `0`, so `"dcab"` sorts completely to **`"abcd"`**.

---

## G. Visual Explanation

```mermaid
flowchart LR
    subgraph C1["Component 1 (root 0)"]
        I0["idx 0: 'd'"] --- I3["idx 3: 'b'"]
    end
    subgraph C2["Component 2 (root 1)"]
        I1["idx 1: 'c'"] --- I2["idx 2: 'a'"]
    end
    C1 --> R1["Sorted: 'b' at 0, 'd' at 3"]
    C2 --> R2["Sorted: 'a' at 1, 'c' at 2"]
```

In Example 1, the two pairs form two disconnected components. Characters sort independently inside each component, producing `"bacd"`.

---

## H. C++ Solution

```cpp
/*
 * Problem: 1202. Smallest String With Swaps
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Union-Find grouping indices and sorting characters per component
 * Time Complexity: O(n log n + p * alpha(n))
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/smallest-string-with-swaps/
 */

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

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        for (auto &p : pairs)
            unite(p[0], p[1]);

        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++)
            groups[find(i)].push_back(i);

        for (auto &g : groups) {
            vector<int> indices = g.second;
            string chars;

            for (int i : indices)
                chars += s[i];

            sort(indices.begin(), indices.end());
            sort(chars.begin(), chars.end());

            for (int i = 0; i < indices.size(); i++)
                s[indices[i]] = chars[i];
        }

        return s;
    }
};
```

### Key Line Explanations
- `find(int x)` — Returns the component representative with **path compression**, flattening the tree for near-constant lookups.
- `unite(int a, int b)` — Merges two components using **union by size**, keeping trees shallow.
- `groups[find(i)].push_back(i);` — Collects all indices belonging to the same connected component.
- `sort(chars.begin(), chars.end());` — Places the smallest available characters at the earliest indices of that component.
- `s[indices[i]] = chars[i];` — Reconstructs the final string in-place.

---

## I. Complexity Analysis

- **Time Complexity:** `O(n log n + p * α(n))`, where `n = s.length`, `p = pairs.length`, and `α(n)` is the inverse Ackermann function (practically constant). Union-Find operations take `O((n + p) * α(n))`, and sorting characters/indices across components takes at most `O(n log n)` total.
- **Space Complexity:** `O(n)` for `parent`, `sz`, `groups`, and temporary per-group buffers.

---

## J. Key Learnings

- **Main DSA concept:** Disjoint Set Union (Union-Find) for connected components + greedy per-component sorting.
- **Key observation:** Unlimited pairwise swaps make every connected component completely permutable (symmetric group).
- **Common mistakes:**
  - Only swapping directly listed pairs once instead of recognizing transitive connectivity.
  - Forgetting path compression or union by size, which can degrade DSU to `O(n)` per operation.
  - Grouping by `parent[i]` directly instead of `find(i)` (some nodes may not yet point straight to the final root!).
- **When to reuse this pattern:** Problems where elements can be freely exchanged/reordered inside connected equivalence classes.
- **Similar problems:**
  - [Minimize Hamming Distance After Swap Operations](https://leetcode.com/problems/minimize-hamming-distance-after-swap-operations/) (Medium)
  - [Process Restricted Friend Requests](https://leetcode.com/problems/process-restricted-friend-requests/) (Hard)
  - [Largest Number After Digit Swaps by Parity](https://leetcode.com/problems/largest-number-after-digit-swaps-by-parity/) (Easy)
  - [Lexicographically Smallest Beautiful String](https://leetcode.com/problems/lexicographically-smallest-beautiful-string/) (Hard)
