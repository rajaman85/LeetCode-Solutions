# 3345. Smallest Divisible Digit Product I

## A. Problem Overview

- **Problem:** 3345. Smallest Divisible Digit Product I
- **Difficulty:** Easy
- **Topics / Patterns:** Math, Enumeration
- **Language:** Rust
- **LeetCode Link:** [https://leetcode.com/problems/smallest-divisible-digit-product-i/](https://leetcode.com/problems/smallest-divisible-digit-product-i/)
- **Solution File:** [3345-smallest-divisible-digit-product-i.rs](./3345-smallest-divisible-digit-product-i.rs)

## B. Understand the Problem

Given integers `n` (`1 <= n <= 100`) and `t` (`1 <= t <= 10`), return the **smallest integer `>= n`** whose product of digits is divisible by `t`.

## C. Examples

- **Example 1:** `n = 10, t = 2` → `10` (digit product `1 * 0 = 0`, divisible by `2`).
- **Example 2:** `n = 15, t = 3` → `16` (`15 -> 5` no; `16 -> 6` divisible by `3`).

## D. Brute Force Approach

Since `t <= 10` and any number containing digit `0` has digit product `0` (divisible by every `t`), a valid number is always found within **at most 10 steps**! Direct enumeration is optimal.

## E. Optimized Approach (Submitted Rust Solution)

Loop `num` from `n` upward (`n..=n + 100`), multiply its digits, and return the first `num` with `product % t == 0`.

## F. Step-by-Step Dry Run

`n = 15, t = 3`:
- `num = 15`: `1 * 5 = 5`, `5 % 3 != 0`
- `num = 16`: `1 * 6 = 6`, `6 % 3 == 0` → return **`16`**.

## G. Visual Explanation

```mermaid
flowchart LR
    A["num = n"] --> B["Compute digit product"]
    B --> C{"product % t == 0?"}
    C -- Yes --> D["Return num"]
    C -- No --> E["num += 1"]
    E --> B
```

## H. Rust Solution

```rust
impl Solution {
    pub fn smallest_number(n: i32, t: i32) -> i32 {
        for num in n..=n + 100 {
            let mut x = num;
            let mut product = 1;

            while x > 0 {
                product *= x % 10;
                x /= 10;
            }

            if product % t == 0 {
                return num;
            }
        }

        -1
    }
}
```

## I. Complexity Analysis

- **Time Complexity:** `O(d * k)` where `k <= 10` candidates are checked (`O(1)` under constraints).
- **Space Complexity:** `O(1)`.

## J. Key Learnings

- **Main Concept:** Remember that `0` is divisible by every positive integer `t`, guaranteeing termination within 10 consecutive integers!
