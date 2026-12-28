# 9. Palindrome Number

## A. Problem Overview

- **Problem:** 9. Palindrome Number
- **Difficulty:** Easy
- **Topics / Patterns:** Math, String
- **Language:** Rust
- **LeetCode Link:** [https://leetcode.com/problems/palindrome-number/](https://leetcode.com/problems/palindrome-number/)
- **Solution File:** [0009-palindrome-number.rs](./0009-palindrome-number.rs)

## B. Understand the Problem

Given a signed 32-bit integer `x`, return `true` if `x` reads the same forward and backward, and `false` otherwise. Negative numbers are never palindromes because of the leading `-` sign.

## C. Examples

- **Example 1:** `x = 121` → `true` (`"121"` reversed is `"121"`).
- **Example 2:** `x = -121` → `false` (`"-121"` reversed is `"121-"`).
- **Example 3:** `x = 10` → `false` (`"10"` reversed is `"01"`).

## D. Brute Force Approach

Converting the integer to a string and comparing it to its reverse is straightforward and `O(d)` (`d` = digits, at most `10`). To meet the no-string follow-up, reverse only the second half of `x` numerically in `O(1)` space.

## E. Optimized Approach (Submitted Rust Solution)

1. Return `false` immediately if `x < 0`.
2. Convert `x` to a `String` `s`.
3. Compare `s.chars()` with `s.chars().rev()` element-by-element using Rust's iterator `.eq(...)` (no second reversed string allocation!).

## F. Step-by-Step Dry Run

| `x` | `x < 0` | `s` | Forward == Reverse | Output |
| :---: | :---: | :---: | :---: | :---: |
| `121` | No | `"121"` | `'1'=='1', '2'=='2', '1'=='1'` | `true` |
| `-121` | Yes | — | — | `false` |
| `10` | No | `"10"` | `'1' != '0'` | `false` |

## G. Visual Explanation

```mermaid
flowchart LR
    A["Input x"] --> B{"x < 0?"}
    B -- Yes --> C["Return false"]
    B -- No --> D["s = x.to_string()"]
    D --> E["Compare s.chars() with s.chars().rev()"]
```

## H. Rust Solution

```rust
impl Solution {
    pub fn is_palindrome(x: i32) -> bool {
        if x < 0 {
            return false;
        }

        let s = x.to_string();
        s.chars().eq(s.chars().rev())
    }
}
```

## I. Complexity Analysis

- **Time Complexity:** `O(d)` where `d` is the number of digits (`<= 10`, effectively `O(1)` for `i32`).
- **Space Complexity:** `O(d)` for the string `s` (no extra reversed copy is allocated).

## J. Key Learnings

- **Main Concept:** Idiomatic Rust iterator comparison (`chars().eq(chars().rev())`).
- **Follow-Up:** Half-reverse integer trick solves this in `O(1)` space without string conversion.
