# 343. Integer Break

## A. Problem Overview

- **Problem Number:** 343
- **Title:** Integer Break
- **Difficulty:** Medium
- **Topics & Patterns:** Math, Dynamic Programming
- **LeetCode URL:** [https://leetcode.com/problems/integer-break/](https://leetcode.com/problems/integer-break/)
- **C++ Solution:** [./0343-integer-break.cpp](./0343-integer-break.cpp)

## B. Understand the Problem

- **What is given?** An integer `n` (`2 <= n <= 58`).
- **What do we need to find?** The **maximum product** achievable by splitting `n` into a sum of `k >= 2` positive integers.
- **Important conditions:**
  - You *must* perform at least one split (`k >= 2`), so for `n = 2` you must split into `1 + 1` (not keep `2`).
  - All parts must be positive integers.
- **Expected output:** A single integer representing the maximum product.

## C. Examples

**Example 1:**

- **Input:** `n = 2`
- **Output:** `1`
- **Explanation:** `2 = 1 + 1`, `1 × 1 = 1`.

**Example 2:**

- **Input:** `n = 10`
- **Output:** `36`
- **Explanation:** `10 = 3 + 3 + 4`, `3 × 3 × 4 = 36`.

**Constraints:**

- `2 <= n <= 58`

## D. Brute Force Approach

Use recursion (or DP) trying every first split `i` from `1` to `n - 1`, taking `max(i * (n - i), i * dp[n - i])`.

- **Time Complexity:** `O(2^n)` pure recursion; **`O(n^2)`** with memoization / bottom-up DP.
- **Space Complexity:** `O(n)` for the DP array.
- **Why optimize?** For `n <= 58`, DP easily passes — however, a crisp math proof shows that optimal factors are almost exclusively **`3`s**, letting us eliminate the DP table altogether and run in `O(1)` space (and even `O(log n)` time using `pow`).

## E. Optimized Approach

The submitted solution uses **greedy factorization into `3`s** (stopping once `n <= 4`).

- **Main observation (Why `3`s maximize the product):**
  - Can any optimal factor be `1` (when `n > 2`)? No — folding `1` into any other factor strictly increases the product.
  - Can any optimal factor be `>= 5`? No — splitting `x >= 5` into `3 + (x - 3)` gives product `3(x - 3) = 3x - 9`, which is strictly greater than `x` whenever `2x > 9` (i.e., **`x >= 5`**!).
  - What about `4`? `2 * 2 = 4`, so `4` ties with splitting into two `2`s — we never need to split `4` into `3 + 1` because `3 * 1 = 3 < 4`!
  - What about three `2`s vs two `3`s? Both sum to `6`, and **`3 * 3 = 9 > 8 = 2 * 2 * 2`**. So whenever we have three `2`s, replacing them with two `3`s improves the product!
- **Putting it together:**
  - Base cases (`n <= 3`, forced to split into at least 2 parts): `n = 2 -> 1*1 = 1`, `n = 3 -> 1*2 = 2`, i.e., **`n - 1`**.
  - For `n >= 4`: repeatedly peel off factors of `3` while `n > 4`. The remaining value is guaranteed to be `2`, `3`, or `4` (never `1`!), so multiply `ans` by that final `n`.
- **Complexity note:** The loop executes `floor((n - 2) / 3)` times (`O(n)`). Note that you can also achieve `O(log n)` time by computing `n / 3` and `n % 3` directly with fast exponentiation.
- **Overflow check:** At the constraint limit `n = 58`, `58 = 3 * 18 + 4`, giving `3^18 * 4 = 1,549,681,956`, which fits safely inside a 32-bit signed `int` (`INT_MAX = 2,147,483,647`).

## F. Step-by-Step Dry Run

Trace on Example 2: `n = 10`.

1. `n <= 3`? No (`10 > 3`).
2. `ans = 1`.

| Iteration | `n > 4`? | `ans *= 3` | `n -= 3` |
|----------:|----------|-----------:|---------:|
| 1 | Yes (`10 > 4`) | `3` | `7` |
| 2 | Yes (`7 > 4`) | `9` | `4` |
| End | No (`4 > 4` false) | Return `9 * 4 = 36` | — |

Output: `36` (`3 * 3 * 4`). Matches Example 2!

Quick check on small values:
- `n = 2` -> `n <= 3` -> `2 - 1 = 1`
- `n = 3` -> `n <= 3` -> `3 - 1 = 2`
- `n = 4` -> loop skipped -> `1 * 4 = 4` (`2 * 2`)
- `n = 5` -> 1 iter (`ans = 3, n = 2`) -> `3 * 2 = 6`
- `n = 6` -> 1 iter (`ans = 3, n = 3`) -> `3 * 3 = 9`

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: int n"] --> B{"n <= 3?"}
    B -- "Yes" --> C["Return n - 1"]
    B -- "No" --> D["ans = 1"]
    D --> E{"n > 4?"}
    E -- "Yes" --> F["ans *= 3, n -= 3"]
    F --> E
    E -- "No" --> G["Return ans * n (n is 2, 3, or 4)"]
```

Stopping at `while (n > 4)` guarantees we never create a wasteful remainder of `1` (`3 + 1 = 4`, where `4 > 3 * 1`).

## H. C++ Solution

```cpp
/*
 * Problem: 343. Integer Break
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Greedy factorization splitting n into factors of 3
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/integer-break/
 */

class Solution {
public:
    int integerBreak(int n) {
        if (n <= 3) return n - 1;

        int ans = 1;

        while (n > 4) {
            ans *= 3;
            n -= 3;
        }

        return ans * n;
    }
};
```

**Code Walkthrough:**

- `if (n <= 3) return n - 1;` handles the mandatory-split requirement for `n = 2` (`1`) and `n = 3` (`2`).
- `while (n > 4)` peels off `3`s only while the remaining sum won't drop to `1`.
- Returning `ans * n` multiplies in the final chunk (`2`, `3`, or `4`).

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - The loop subtracts `3` each iteration, running roughly `n / 3` times (at most 18 iterations for `n <= 58`).
  - *(Note: Direct division `n / 3` and `n % 3` with binary exponentiation achieves `O(log n)` time.)*
- **Space Complexity:** `O(1)` — only two integer variables are used.

## J. Key Learnings

- **Main DSA Concept:** **AM-GM / Greedy Integer Factorization** — the integer closest to `e ≈ 2.718` maximizes the product for a fixed sum, which is **`3`**.
- **Key Observation:** Use `while (n > 4)` rather than `while (n >= 3)` so a trailing `4` stays `4` (`2 * 2`) instead of splitting into `3 + 1`.
- **Common Mistakes:**
  - Forgetting the `k >= 2` constraint for `n = 2` and `n = 3` (returning `2` and `3` instead of `1` and `2`).
  - Using `while (n >= 3)` and turning `4` into `3 * 1 = 3`.
- **When to Reuse This Pattern:** Any "split integer sum to maximize product" optimization (including the Hard follow-up with modular exponentiation).
- **Similar Problems:**
  - [Maximize Number of Nice Divisors](https://leetcode.com/problems/maximize-number-of-nice-divisors/) (Hard)
