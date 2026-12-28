# 3731. Find Missing Elements

## A. Problem Overview

- **Problem:** 3731. Find Missing Elements
- **Difficulty:** Easy
- **Topics / Patterns:** Array, Hash Table, Sorting
- **Language:** Rust
- **LeetCode Link:** [https://leetcode.com/problems/find-missing-elements/](https://leetcode.com/problems/find-missing-elements/)
- **Solution File:** [3731-find-missing-elements.rs](./3731-find-missing-elements.rs)

## B. Understand the Problem

You are given an array `nums` of unique integers that originally contained **every integer** in some consecutive range `[min_val, max_val]`. Both endpoints (`min_val` and `max_val`) are still present in `nums`.

Return a **sorted list** of all integers missing between `min_val` and `max_val` (or an empty list if none are missing).

## C. Examples

- **Example 1:** `nums = [1,4,2,5]` → **`[3]`** (full range `[1, 2, 3, 4, 5]`; only `3` is missing).
- **Example 2:** `nums = [7,8,6,9]` → **`[]`** (full range `[6, 7, 8, 9]`; nothing is missing).
- **Example 3:** `nums = [5,1]` → **`[2, 3, 4]`** (full range `[1, 2, 3, 4, 5]`).

## D. Brute Force Approach

Find `min_val` and `max_val`, then for every integer `x` in `[min_val, max_val]`, scan the entire `nums` array to check if `x` exists.

- **Time Complexity:** `O(n * (max - min))`.
- **Space Complexity:** `O(1)`.

## E. Optimized Approach

Put all elements of `nums` into a **`HashSet`** for `O(1)` average lookup:

1. Compute `min_val` and `max_val` using Rust iterators.
2. Move `nums` into a `HashSet<i32>` called `seen`.
3. Iterate `min_val..=max_val` in ascending order (so the result is automatically sorted!) and keep every `x` where `!seen.contains(&x)`.

## F. Step-by-Step Dry Run

`nums = [1, 4, 2, 5]`:

| `x` in `1..=5` | `seen.contains(&x)` | Keep in result? |
| :---: | :---: | :---: |
| 1 | `true` | No |
| 2 | `true` | No |
| 3 | `false` | **Yes** |
| 4 | `true` | No |
| 5 | `true` | No |

Result: **`[3]`**.

## G. Visual Explanation

```mermaid
flowchart LR
    A["nums: [1, 4, 2, 5]"] --> B["min = 1, max = 5"]
    A --> C["seen HashSet: {1, 2, 4, 5}"]
    B --> D["Scan x in 1..=5"]
    C --> D
    D --> E["Filter !seen.contains(&x) -> [3]"]
```

## H. Rust Solution

```rust
use std::collections::HashSet;

impl Solution {
    pub fn find_missing_elements(nums: Vec<i32>) -> Vec<i32> {
        let min_val = *nums.iter().min().unwrap();
        let max_val = *nums.iter().max().unwrap();

        let seen: HashSet<i32> = nums.into_iter().collect();

        (min_val..=max_val)
            .filter(|x| !seen.contains(x))
            .collect()
    }
}
```

- `min()` and `max()` borrow `nums` via `.iter()` before `nums.into_iter().collect()` consumes it into `seen`, avoiding an extra clone.
- Iterating the inclusive range `min_val..=max_val` produces missing values already sorted without needing a `.sort()` call.

## I. Complexity Analysis

- **Time Complexity:** `O(n + (max - min))` — computing min/max and building `seen` take `O(n)`, and scanning the range takes `O(max - min)`.
- **Space Complexity:** `O(n)` — for the `HashSet` (excluding the output vector).

## J. Key Learnings

- **Main Concept:** Set-based membership check combined with ordered range iteration.
- **Common Mistake:** Using `min_val..max_val` (exclusive) vs `min_val..=max_val` (inclusive), or forgetting that `nums` must be read for `min`/`max` before moving it with `into_iter()`.
- **When to Reuse:** Finding gaps in a bounded integer range when sorting isn't needed or range size is small.
