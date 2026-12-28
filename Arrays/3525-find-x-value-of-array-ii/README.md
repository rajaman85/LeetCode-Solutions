# 3525. Find X Value of Array II

## A. Problem Overview

- **Problem:** 3525. Find X Value of Array II
- **Difficulty:** Hard
- **Topics / Patterns:** Array, Math, Segment Tree
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/find-x-value-of-array-ii/](https://leetcode.com/problems/find-x-value-of-array-ii/)
- **Solution File:** [3525-find-x-value-of-array-ii.cpp](./3525-find-x-value-of-array-ii.cpp)

## B. Understand the Problem

You are given an integer array `nums`, a small modulus `k` (`1 <= k <= 5`), and queries `[index, value, start, x]`.

For each query:
1. Permanently update `nums[index] = value`.
2. Ignore everything before `start` (remove prefix `nums[0..start-1]`).
3. Count how many **prefixes** of the remaining subarray `nums[start..n-1]` (obtained by removing any suffix, possibly empty) have product `% k == x`.

Note how this differs from **3524**: here the left boundary is fixed at `start`, and updates occur online.

## C. Examples

- **Example 1:** `nums = [1,2,3,4,5], k = 3, queries = [[2,2,0,2],[3,3,3,0],[0,1,0,1]]` → **`[2, 2, 2]`**
  - Query 0: `nums = [1,2,2,4,5]`, slice `[0..4]`. Prefix products `% 3` are `[1, 2, 1, 1, 2]` → two `2`s.
  - Query 1: `nums = [1,2,2,3,5]`, slice `[3..4] = [3,5]`. Prefix products `% 3` are `[0, 0]` → two `0`s.
  - Query 2: `nums = [1,2,2,3,5]`, slice `[0..4]`. Prefix products `% 3` are `[1, 2, 1, 0, 0]` → two `1`s.
- **Example 2:** `nums = [1,2,4,8,16,32], k = 4, queries = [[0,2,0,2],[0,2,0,1]]` → **`[1, 0]`**
- **Example 3:** `nums = [1,1,2,1,1], k = 2, queries = [[2,1,0,1]]` → **`[5]`**

## D. Brute Force Approach

For each query, apply `nums[index] = value` and walk from `start` to `n - 1` multiplying modulo `k` while counting remainder `x`.

- **Time Complexity:** `O(q * n)` — too slow when `n <= 10^5` and `q <= 2 * 10^4`.
- **Space Complexity:** `O(1)`.

## E. Optimized Approach

Notice that prefix product counts over a range `[L, R]` are **associative**! That makes them a textbook **Segment Tree** problem:

Each tree node stores for its segment `[l, r]`:
- `prod`: the product of **all** elements in `[l, r]` modulo `k` (identity = `1`).
- `cnt[0..k-1]`: how many non-empty **prefixes** of `[l, r]` have product modulo `k == i` (identity = all zeros).

To merge left child `a` and right child `b`:
1. `res.prod = (a.prod * b.prod) % k`.
2. Every prefix entirely inside `a` keeps its remainder: `res.cnt[i] += a.cnt[i]`.
3. Every prefix ending inside `b` is prefixed by the entire segment `a`, so its remainder becomes `(a.prod * i) % k`: `res.cnt[(a.prod * i) % k] += b.cnt[i]`.

Then each query performs one point `update` and one range `query(1, 0, n - 1, start, n - 1)`, returning `res.cnt[x]`.

## F. Step-by-Step Dry Run

Merging Example 1's Query 0 array `[1, 2, 2, 4, 5]` (`k = 3`):

- Left half `a = [1, 2, 2]` (mod 3: `1, 2, 2`):
  - Prefix products: `1`, `2`, `4 % 3 = 1` → `a.prod = 1`, `a.cnt = [0, 2, 1]`.
- Right half `b = [4, 5]` (mod 3: `1, 2`):
  - Prefix products: `1`, `2` → `b.prod = 2`, `b.cnt = [0, 1, 1]`.
- Merge `a` and `b`:
  - `res.prod = (1 * 2) % 3 = 2`.
  - From `a`: `res.cnt = [0, 2, 1]`.
  - From `b` shifted by `a.prod = 1`: `res.cnt[1] += 1`, `res.cnt[2] += 1` → `res.cnt = [0, 3, 2]`.
  - Query asks for `x = 2` → **`res.cnt[2] = 2`**.

## G. Visual Explanation

```mermaid
flowchart TD
    L["Left Node a: prod, cnt[0..k-1]"] --> M["Merge(a, b)"]
    R["Right Node b: prod, cnt[0..k-1]"] --> M
    M --> P["res.prod = (a.prod * b.prod) % k"]
    M --> C1["res.cnt[i] += a.cnt[i]"]
    M --> C2["res.cnt[(a.prod * i) % k] += b.cnt[i]"]
```

## H. C++ Solution

```cpp
class Solution {
    struct Node {
        int prod = 1;
        int cnt[5] = {};
    };

    int n, k;
    vector<Node> tree;

    Node merge(Node a, Node b) {
        Node res;
        res.prod = (a.prod * b.prod) % k;

        for (int i = 0; i < k; i++) {
            res.cnt[i] += a.cnt[i];
            res.cnt[(a.prod * i) % k] += b.cnt[i];
        }

        return res;
    }

    void build(int node, int l, int r, vector<int>& nums) {
        if (l == r) {
            int v = nums[l] % k;
            tree[node].prod = v;
            tree[node].cnt[v] = 1;
            return;
        }

        int mid = (l + r) / 2;

        build(node * 2, l, mid, nums);
        build(node * 2 + 1, mid + 1, r, nums);

        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    void update(int node, int l, int r, int idx, int val) {
        if (l == r) {
            val %= k;
            tree[node] = Node();
            tree[node].prod = val;
            tree[node].cnt[val] = 1;
            return;
        }

        int mid = (l + r) / 2;

        if (idx <= mid)
            update(node * 2, l, mid, idx, val);
        else
            update(node * 2 + 1, mid + 1, r, idx, val);

        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    Node query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql)
            return Node();

        if (ql <= l && r <= qr)
            return tree[node];

        int mid = (l + r) / 2;

        Node left = query(node * 2, l, mid, ql, qr);
        Node right = query(node * 2 + 1, mid + 1, r, ql, qr);

        return merge(left, right);
    }

public:
    vector<int> resultArray(vector<int>& nums, int k, vector<vector<int>>& queries) {
        vector<int> veltrunigo = nums;

        n = veltrunigo.size();
        this->k = k;

        tree.resize(4 * n);

        build(1, 0, n - 1, veltrunigo);

        vector<int> ans;

        for (auto& q : queries) {
            int index = q[0];
            int value = q[1];
            int start = q[2];
            int x = q[3];

            update(1, 0, n - 1, index, value);

            Node res = query(1, 0, n - 1, start, n - 1);

            ans.push_back(res.cnt[x]);
        }

        return ans;
    }
};
```

- `Node()` defaults to `prod = 1` and `cnt = {0}`, which is the exact neutral element when an out-of-range recursive call returns.
- `cnt[5]` uses a fixed-size stack array instead of a `vector<int>` to eliminate heap allocations inside `merge`.

## I. Complexity Analysis

- **Time Complexity:** `O((n + q log n) * k)` — building takes `O(n * k)` and each of the `q` queries performs one update and one query taking `O(k log n)`.
- **Space Complexity:** `O(n * k)` — segment tree of `4 * n` nodes, each storing `k <= 5` counts.

## J. Key Learnings

- **Main Concept:** Segment tree monoids for online range prefix-product queries modulo a small constant.
- **Common Mistake:** Forgetting to reset `tree[node] = Node()` in `update()` (leaving old `cnt` entries non-zero), or merging in the wrong order (`b` before `a`).
- **When to Reuse:** Whenever range queries ask for prefix properties after point updates and the state size (`k`) is tiny.
