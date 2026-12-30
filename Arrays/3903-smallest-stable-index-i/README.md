# 3903. Smallest Stable Index I

## A. Problem Overview

- **Problem:** 3903. Smallest Stable Index I
- **Difficulty:** Easy
- **Topics / Patterns:** Array, Prefix Sum (Prefix Max & Suffix Min)
- **Language:** Rust
- **LeetCode Link:** [https://leetcode.com/problems/smallest-stable-index-i/](https://leetcode.com/problems/smallest-stable-index-i/)
- **Solution File:** [3903-smallest-stable-index-i.rs](./3903-smallest-stable-index-i.rs)

## B. Understand the Problem

For each index `i`, define its instability score as `max(nums[0..i]) - min(nums[i..n-1])`. Return the **smallest index `i`** with instability score `<= k`, or `-1` if none exists.

## C. Examples

- **Example 1:** `nums = [5,0,1,4], k = 3` → **`3`** (`5 - 4 = 1 <= 3`).
- **Example 2:** `nums = [3,2,1], k = 1` → **`-1`** (every index has score `2`).

## D. Brute Force Approach

Recompute prefix max and suffix min for every index `i`.

- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

## E. Optimized Approach

1. Precompute `suffix_min[i] = min(nums[i..n-1])` scanning right to left.
2. Sweep `i` left to right maintaining running `prefix_max = max(prefix_max, nums[i])`.
3. Return the first `i` where `prefix_max - suffix_min[i] <= k`.

## F. Step-by-Step Dry Run

`nums = [5, 0, 1, 4], k = 3` → `suffix_min = [0, 0, 1, 4]`:

| `i` | `prefix_max` | `suffix_min[i]` | Score | `<= 3`? |
| :---: | :---: | :---: | :---: | :---: |
| 0 | 5 | 0 | 5 | No |
| 1 | 5 | 0 | 5 | No |
| 2 | 5 | 1 | 4 | No |
| 3 | 5 | 4 | **`1`** | **Yes → `3`** |

## G. Visual Explanation

```mermaid
flowchart LR
    A["Build suffix_min right-to-left"] --> B["Scan i = 0..n-1 tracking prefix_max"]
    B --> C{"prefix_max - suffix_min[i] <= k?"}
    C -- Yes --> D["Return i"]
    C -- No --> B
```

## H. Rust Solution

```rust
impl Solution {
    pub fn first_stable_index(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let mut suffix_min = vec![0; n];

        suffix_min[n - 1] = nums[n - 1];

        for i in (0..n - 1).rev() {
            suffix_min[i] = suffix_min[i + 1].min(nums[i]);
        }

        let mut prefix_max = 0;

        for i in 0..n {
            prefix_max = prefix_max.max(nums[i]);

            if prefix_max - suffix_min[i] <= k {
                return i as i32;
            }
        }

        -1
    }
}
```

- Same optimal `O(n)` algorithm works cleanly for the larger constraints in **3904. Smallest Stable Index II**.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`.
- **Space Complexity:** `O(n)`.

## J. Key Learnings

- **Main Concept:** Precomputing suffix minimums eliminates repeated inner scans.
- **Common Mistake:** Using `suffix_min[i + 1]` instead of `suffix_min[i]` (index `i` is included in **both** `0..=i` and `i..n`).
