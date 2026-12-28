# 3524. Find X Value of Array I

## A. Problem Overview

- **Problem:** 3524. Find X Value of Array I
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Math, Dynamic Programming (Rolling DP)
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/find-x-value-of-array-i/](https://leetcode.com/problems/find-x-value-of-array-i/)
- **Solution File:** [3524-find-x-value-of-array-i.cpp](./3524-find-x-value-of-array-i.cpp)

## B. Understand the Problem

You are given an array `nums` of positive integers and a small integer `k` (`1 <= k <= 5`).

Removing a non-overlapping prefix and suffix while keeping `nums` non-empty is simply choosing a **non-empty contiguous subarray**. For every remainder `x` from `0` to `k - 1`, return how many non-empty subarrays have a product whose remainder modulo `k` equals `x`.

## C. Examples

- **Example 1:** `nums = [1,2,3,4,5], k = 3` → **`[9, 2, 4]`**
  - There are `15` total subarrays: `9` contain `3` (so product `% 3 == 0`), `2` give remainder `1` (`[1]` and `[4]`), and `4` give remainder `2` (`[1,2]`, `[2]`, `[4,5]`, `[5]`).
- **Example 2:** `nums = [1,2,4,8,16,32], k = 4` → **`[18, 1, 2, 0]`**
  - Only `[1]` gives remainder `1`, `[1,2]` and `[2]` give remainder `2`, `0` give remainder `3`, and all remaining `18` subarrays are divisible by `4`.
- **Example 3:** `nums = [1,1,2,1,1], k = 2` → **`[9, 6]`**

## D. Brute Force Approach

Check every subarray `(l, r)`, multiply elements modulo `k`, and increment `ans[prod]`.

- **Time Complexity:** `O(n^2)` — times out for `n <= 10^5`.
- **Space Complexity:** `O(k)`.

## E. Optimized Approach

Because `k <= 5`, we only care about the remainder modulo `k` — never the actual huge product:

- Let `dp[r]` be the number of subarrays **ending at the previous index** whose product modulo `k` is `r`.
- For the current value `num`, let `x = num % k`. We build a fresh array `next[0..k-1]`:
  1. Start a new subarray `[num]`: `next[x]++`.
  2. Extend every previous subarray with remainder `r`: `next[(r * x) % k] += dp[r]`.
- Add `next[r]` into the global answer `ans[r]`, then set `dp = next`.

## F. Step-by-Step Dry Run

`nums = [1, 2, 3, 4, 5], k = 3`:

| Step | `num` | `x = num % 3` | Previous `dp` | `next` (subarrays ending here) | Cumulative `ans` |
| :---: | :---: | :---: | :---: | :---: | :---: |
| 1 | 1 | 1 | `[0, 0, 0]` | `[0, 1, 0]` | `[0, 1, 0]` |
| 2 | 2 | 2 | `[0, 1, 0]` | `[0, 0, 2]` | `[0, 1, 2]` |
| 3 | 3 | 0 | `[0, 0, 2]` | `[3, 0, 0]` | `[3, 1, 2]` |
| 4 | 4 | 1 | `[3, 0, 0]` | `[3, 1, 0]` | `[6, 2, 2]` |
| 5 | 5 | 2 | `[3, 1, 0]` | `[3, 0, 2]` | **`[9, 2, 4]`** |

## G. Visual Explanation

```mermaid
flowchart LR
    A["Previous dp[r]"] --> B["Extend by x = num % k"]
    B --> C["next[(r * x) % k] += dp[r]"]
    D["Single element [num]"] --> E["next[x]++"]
    C --> F["ans[r] += next[r] and dp = next"]
    E --> F
```

## H. C++ Solution

```cpp
class Solution {
public:
    vector<long long> resultArray(vector<int>& nums, int k) {
        vector<long long> ans(k, 0), dp(k, 0);

        for (int num : nums) {
            vector<long long> next(k, 0);

            int x = num % k;

            next[x]++;

            for (int r = 0; r < k; r++) {
                next[(r * x) % k] += dp[r];
            }

            for (int r = 0; r < k; r++) {
                ans[r] += next[r];
            }

            dp = next;
        }

        return ans;
    }
};
```

- `long long` is required for `ans` and `dp` because the number of subarrays can reach `n * (n + 1) / 2 ≈ 5 * 10^9`.
- Writing into a fresh `next` vector guarantees we don't accidentally multiply the same element twice in one iteration.

## I. Complexity Analysis

- **Time Complexity:** `O(n * k)` — for each of the `n` elements we iterate over `k` remainders.
- **Space Complexity:** `O(k)` — only `ans`, `dp`, and `next` of size `k` are stored.

## J. Key Learnings

- **Main Concept:** Counting subarrays ending at each index with modular arithmetic state compression.
- **Common Mistake:** Updating `dp` in-place during the remainder loop, or using `int` instead of `long long` for subarray counts.
- **When to Reuse:** Any subarray sum/product/XOR counting problem modulo a small `k` (see also `3525` for the segment-tree query variant).
