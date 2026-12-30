# 3904. Smallest Stable Index II

## A. Problem Overview

- **Problem:** 3904. Smallest Stable Index II
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Prefix Sum (Prefix Max & Suffix Min)
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/smallest-stable-index-ii/](https://leetcode.com/problems/smallest-stable-index-ii/)
- **Solution File:** [3904-smallest-stable-index-ii.cpp](./3904-smallest-stable-index-ii.cpp)

## B. Understand the Problem

Identical to **3903**, with larger constraints requiring `O(n)` time: return the smallest index `i` such that `max(nums[0..i]) - min(nums[i..n-1]) <= k`, or `-1` if none exists.

## C. Examples

- **Example 1:** `nums = [5,0,1,4], k = 3` → **`3`** (`5 - 4 = 1 <= 3`).
- **Example 2:** `nums = [3,2,1], k = 1` → **`-1`** (every index has score `2`).

## D. Brute Force Approach

Compute `max(nums[0..i])` and `min(nums[i..n-1])` freshly for each `i`.

- **Time Complexity:** `O(n^2)` — times out on larger constraints.
- **Space Complexity:** `O(1)`.

## E. Optimized Approach

1. Precompute `suffix[i] = min(nums[i..n-1])` from right to left.
2. Scan `i` from `0` to `n - 1`, maintaining running `prefixMax = max(prefixMax, nums[i])`.
3. Return the first `i` satisfying `prefixMax - suffix[i] <= k`, or `-1`.

## F. Step-by-Step Dry Run

`nums = [5, 0, 1, 4], k = 3` → `suffix = [0, 0, 1, 4]`:

| `i` | `prefixMax` | `suffix[i]` | `prefixMax - suffix[i]` | `<= 3`? |
| :---: | :---: | :---: | :---: | :---: |
| 0 | 5 | 0 | 5 | No |
| 1 | 5 | 0 | 5 | No |
| 2 | 5 | 1 | 4 | No |
| 3 | 5 | 4 | **`1`** | **Yes → `3`** |

## G. Visual Explanation

```mermaid
flowchart LR
    A["Build suffix[i] = min(nums[i], suffix[i+1])"] --> B["Sweep i = 0..n-1 updating prefixMax"]
    B --> C{"prefixMax - suffix[i] <= k?"}
    C -- Yes --> D["Return i"]
    C -- No --> B
```

## H. C++ Solution

```cpp
class Solution {
public:
    int firstStableIndex(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> suffix(n);

        suffix[n - 1] = nums[n - 1];

        for (int i = n - 2; i >= 0; i--) {
            suffix[i] = min(nums[i], suffix[i + 1]);
        }

        int prefixMax = 0;

        for (int i = 0; i < n; i++) {
            prefixMax = max(prefixMax, nums[i]);

            if (prefixMax - suffix[i] <= k)
                return i;
        }

        return -1;
    }
};
```

- Running `prefixMax` inline avoids allocating a second prefix array.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — one backward pass + one forward pass.
- **Space Complexity:** `O(n)` — for `suffix`.

## J. Key Learnings

- **Main Concept:** Prefix max + suffix min splits range queries at `i` cleanly in linear time.
- **Common Mistake:** Starting `suffix` loop at `n - 1` instead of `n - 2` (out-of-bounds access on `suffix[i + 1]`).
