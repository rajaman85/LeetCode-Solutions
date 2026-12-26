# 503. Next Greater Element II

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 503 |
| **Title** | Next Greater Element II |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Stack, Monotonic Stack |
| **LeetCode URL** | [https://leetcode.com/problems/next-greater-element-ii/](https://leetcode.com/problems/next-greater-element-ii/) |
| **C++ Solution** | [0503-next-greater-element-ii.cpp](./0503-next-greater-element-ii.cpp) |

## B. Understand the Problem

- **What is given?** A circular integer array `nums`, meaning after the last element `nums[n - 1]`, traversal wraps around back to `nums[0]`.
- **What do we need to find?** For every index `i`, find the first element strictly greater than `nums[i]` when moving forward circularly. If no such element exists (i.e., `nums[i]` is the global maximum), put `-1`.
- **Conditions:**
  - Duplicate values are allowed (unlike Next Greater Element I).
  - Elements can be negative (down to `-10^9`), so we cannot use a sentinel value like `0` for "not found".
- **Expected output:** A vector `ans` of length `n` where `ans[i]` is the circular next greater value for `nums[i]`, or `-1`.

### Constraints

- 1 <= nums.length <= 10^(4)
- -10^(9) <= nums[i] <= 10^(9)

## C. Examples

**Example 1:**

- **Input:** `nums = [1,2,1]`
- **Output:** `[2,-1,2]`
- **Explanation:**
  - First `1` (index `0`): next greater is `2` (index `1`).
  - `2` (index `1`): no element is strictly greater than `2`, so `-1`.
  - Second `1` (index `2`): wraps around to index `0` (`1`, not greater), then index `1` (`2`, greater!), so `2`.

**Example 2:**

- **Input:** `nums = [1,2,3,4,3]`
- **Output:** `[2,3,4,-1,4]`
- **Explanation:** Every element except `4` finds a larger element moving forward; the last `3` wraps around past `1, 2, 3` and finds `4`.

## D. Brute Force Approach

For each index `i` from `0` to `n - 1`:
1. Check offset `step` from `1` to `n - 1`.
2. Let `j = (i + step) % n`.
3. The first time `nums[j] > nums[i]`, set `ans[i] = nums[j]` and break.
4. If no step succeeds, keep `ans[i] = -1`.

- **Time Complexity:** `O(n^2)` — in the worst case (e.g., all equal elements), every index checks all `n - 1` other elements.
- **Space Complexity:** `O(1)` auxiliary (excluding output).
- **Why optimize?** With `n <= 10^4`, `O(n^2)` can reach `10^8` iterations. A circular array can be "unrolled" virtually to length `2n` and solved in one monotonic-stack pass.

## E. Optimized Approach

- **Main observation:** Any circular wrap-around search starting at index `i` sees at most `n - 1` elements after it — all of which lie inside the doubled array `nums + nums` (indices `0` to `2n - 1`).
- **Data structures:**
  1. `vector<int> ans(n, -1)`: pre-filled with `-1` so unresolved elements automatically keep `-1`.
  2. `stack<int> st`: a **monotonic decreasing stack of indices** (not values, because `nums` can contain duplicates!).
- **Why it works:**
  - Loop `i` from `0` to `2 * n - 1`, and map back to the real array index with `idx = i % n`.
  - While `st` is non-empty and `nums[idx] > nums[st.top()]`, `nums[idx]` is the first strictly greater value circularly after `st.top()`. Record `ans[st.top()] = nums[idx]` and pop.
  - **Only push when `i < n`!** We only need to *find* answers for the first copy of every index (`0..n-1`). During the second pass (`i = n..2n-1`), elements act solely as candidates to resolve indices still waiting on the stack.
- **Beginner intuition:** Imagine placing a mirror copy of the array right behind the original. You walk through the original lineup putting waiting indices onto the stack; then you walk through the mirror copy just to give anyone still waiting a second chance to see elements that were originally behind them.

## F. Step-by-Step Dry Run

Input: `nums = [1, 2, 1]` (`n = 3`), initialized `ans = [-1, -1, -1]`, `st = []`.

| `i` | `idx = i % 3` | `nums[idx]` | Action | `st` (indices) | `ans` |
| --- | --- | --- | --- | --- | --- |
| 0 | 0 | 1 | Stack empty; `i < 3` -> push `0` | `[0]` | `[-1, -1, -1]` |
| 1 | 1 | 2 | `nums[0]=1 < 2` -> `ans[0]=2`, pop `0`; `i < 3` -> push `1` | `[1]` | `[2, -1, -1]` |
| 2 | 2 | 1 | `nums[1]=2 < 1` false; `i < 3` -> push `2` | `[1, 2]` | `[2, -1, -1]` |
| 3 | 0 | 1 | `nums[2]=1 < 1` false; `i >= 3` -> no push | `[1, 2]` | `[2, -1, -1]` |
| 4 | 1 | 2 | `nums[2]=1 < 2` -> `ans[2]=2`, pop `2`; `nums[1]=2 < 2` false; no push | `[1]` | `[2, -1, 2]` |
| 5 | 2 | 1 | `nums[1]=2 < 1` false; `i >= 3` -> no push | `[1]` | `[2, -1, 2]` |

Index `1` (value `2`) remains on the stack, keeping its initialized value `-1`. Final output: **`[2, -1, 2]`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["ans(n, -1), empty stack st"] --> B["Loop i = 0 to 2*n - 1"]
    B --> C["idx = i % n"]
    C --> D{"st not empty AND nums[idx] > nums[st.top()]?"}
    D -->|Yes| E["ans[st.top()] = nums[idx]; st.pop()"]
    E --> D
    D -->|No| F{"i < n?"}
    F -->|Yes| G["st.push(idx)"]
    F -->|No| H["Skip push (wrap pass)"]
    G --> I{"More iterations?"}
    H --> I
    I -->|Yes| B
    I -->|No| J["Return ans"]
```

The first half (`i < n`) populates the stack with all indices, and the second half (`n <= i < 2n`) wraps around to resolve any indices whose next greater element lay to their left.

## H. C++ Solution

```cpp
/*
 * Problem: 503. Next Greater Element II
 * Difficulty: Medium
 * Primary Topic: Stack and Queue
 * Approach: Circular monotonic decreasing stack scanning 2 * n indices
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/next-greater-element-ii/
 */

class Solution {
public:
    vector<int> nextGreaterElements(vector<int>& nums) {
        int n = nums.size();

        vector<int> ans(n, -1);
        stack<int> st;

        for (int i = 0; i < 2 * n; i++) {
            int idx = i % n;

            while (!st.empty() && nums[idx] > nums[st.top()]) {
                ans[st.top()] = nums[idx];
                st.pop();
            }

            if (i < n) {
                st.push(idx);
            }
        }

        return ans;
    }
};
```

### Code Walkthrough

- `vector<int> ans(n, -1);` initializes every slot to `-1` so maximum elements never need special cleanup after the loop.
- `int idx = i % n;` simulates doubling the array without allocating `O(2n)` extra memory.
- `while (!st.empty() && nums[idx] > nums[st.top()])` compares values strictly (`>`), resolving every waiting index whose value is smaller than `nums[idx]`.
- `if (i < n) st.push(idx);` guarantees each index `0..n-1` enters the stack exactly once, keeping stack size bounded by `n`.
- Standalone compilation note: omits `#include <vector>` and `<stack>` (auto-included by LeetCode).

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — the loop runs `2n` times, and each of the `n` indices is pushed onto `st` exactly once and popped at most once. Total stack work is `O(n)`.
- **Space Complexity:** `O(n)` — `st` holds at most `n` indices, and `ans` stores `n` integers.

## J. Key Learnings

- **Main DSA concept:** Circular array simulation via modulo indexing (`i % n`) + monotonic decreasing stack of indices.
- **Key observation:** Storing **indices** instead of values handles duplicate elements effortlessly, and iterating `0..2n-1` handles wrap-around without copying the array.
- **Common mistakes:**
  - Pushing indices during the second pass (`i >= n`), which duplicates work and can overwrite answers.
  - Using `>=` instead of `>`, wrongly treating equal elements as "greater".
  - Using a hash map keyed by value like problem 496 (breaks on duplicate values).
- **When to reuse this pattern:** Any "next greater/smaller" question on a **circular** array or ring buffer.
- **Similar problems:**
  - [Next Greater Element I](https://leetcode.com/problems/next-greater-element-i/) (Easy)
  - [Next Greater Element III](https://leetcode.com/problems/next-greater-element-iii/) (Medium)
  - [Maximum and Minimum Sums of at Most Size K Subarrays](https://leetcode.com/problems/maximum-and-minimum-sums-of-at-most-size-k-subarrays/) (Hard)
