# 3622. Check Divisibility by Digit Sum and Product

## A. Problem Overview

- **Problem #:** 3622
- **Title:** Check Divisibility by Digit Sum and Product
- **Difficulty:** Easy
- **Topics & Patterns:** Math, Digit Extraction
- **LeetCode URL:** [https://leetcode.com/problems/check-divisibility-by-digit-sum-and-product/](https://leetcode.com/problems/check-divisibility-by-digit-sum-and-product/)
- **C++ Solution:** [3622-check-divisibility-by-digit-sum-and-product.cpp](./3622-check-divisibility-by-digit-sum-and-product.cpp)

## B. Understand the Problem

- **What is given?** A positive integer `n` (`1 <= n <= 10^6`).
- **What to find?** Whether `n` is evenly divisible by `(digit_sum(n) + digit_product(n))`.
- **Conditions:**
  - Extract every base-10 digit of `n`.
  - Compute the sum of its digits and the product of its digits.
  - Add those two values together and check if `n % (sum + product) == 0`.
- **Expected output?** `true` if divisible, `false` otherwise.

## C. Examples

### Example 1

```text
Input: n = 99
Output: true
Explanation:
Since 99 is divisible by the sum (9 + 9 = 18) plus product (9 * 9 = 81) of its digits (total 99), the output is true.
```

`18 + 81 = 99`, and `99 % 99 == 0`.

### Example 2

```text
Input: n = 23
Output: false
Explanation:
Since 23 is not divisible by the sum (2 + 3 = 5) plus product (2 * 3 = 6) of its digits (total 11), the output is false.
```

`5 + 6 = 11`, and `23 % 11 == 1 != 0`.

### Constraints

- `1 <= n <= 10^(6)`

## D. Brute Force Approach

Converting `n` to a string (`to_string(n)`), iterating characters, converting each with `c - '0'`, accumulating `sum` and `pdt`, and checking `n % (sum + pdt) == 0` has the same `O(log10 n)` time complexity, though it allocates a tiny string buffer. Using arithmetic `% 10` and `/ 10` avoids string conversion altogether.

## E. Optimized Approach

- **Main observation:** Repeatedly taking `n % 10` extracts the last decimal digit, and `n /= 10` strips it off until `n` reaches `0`.
- **Data structures:** Four integer variables: `org` (preserves original `n` because the loop modifies `n`), `sum = 0`, `pdt = 1`, and `dig`.
- **Why it is safe from division by zero:** Because `n >= 1`, at least one digit is non-zero, so `sum >= 1` and `pdt >= 0`, guaranteeing `sum + pdt >= 1` even when `n` contains `0` digits (e.g., `n = 10` -> `sum = 1, pdt = 0, sum + pdt = 1`).
- **Overflow check:** For `n <= 10^6`, the largest possible digit product is `9^6 = 531,441`, and max digit sum is `54`, so `sum + pdt <= 531,495`, fitting comfortably in a 32-bit `int`.
- **Beginner intuition:** Whenever you need to examine digits of a positive integer without converting to text, save a copy of `n` first, then peel off digits from right to left using `% 10` and `/ 10`.

## F. Step-by-Step Dry Run

Trace with **Example 1:** `n = 99`. Initialize `org = 99, sum = 0, pdt = 1`.

| Iteration | `n` (before) | `dig = n % 10` | `sum` | `pdt` | `n /= 10` |
| --- | --- | --- | --- | --- | --- |
| 1 | `99` | `9` | `0 + 9 = 9` | `1 * 9 = 9` | `9` |
| 2 | `9` | `9` | `9 + 9 = 18` | `9 * 9 = 81` | `0` |

Loop exits because `n == 0`. Final check: `org % (sum + pdt) == 0` -> `99 % (18 + 81) == 0` -> `99 % 99 == 0` -> returns **`true`**.

*(Example 2 check, `n = 23`: `dig=3 -> sum=3, pdt=3, n=2`; `dig=2 -> sum=5, pdt=6, n=0`; `23 % 11 == 1 != 0` -> `false`.)*

## G. Visual Explanation

```mermaid
flowchart TD
    A["Initialize org = n, sum = 0, pdt = 1"] --> B{"n != 0?"}
    B -- Yes --> C["dig = n % 10"]
    C --> D["sum += dig, pdt *= dig"]
    D --> E["n /= 10"]
    E --> B
    B -- No --> F{"org % (sum + pdt) == 0?"}
    F -- Yes --> G["Return true"]
    F -- No --> H["Return false"]
```

Keeping `org = n` before the loop ensures the original input value is still intact for the final divisibility check after `n` has been reduced to `0`.

## H. C++ Solution

```cpp
/*
 * Problem: 3622. Check Divisibility by Digit Sum and Product
 * Difficulty: Easy
 * Primary Topic: Math
 * Approach: Compute digit sum and product and check divisibility
 * Time Complexity: O(log10 n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/check-divisibility-by-digit-sum-and-product/
 */

class Solution {
public:
    bool checkDivisibility(int n) {
        int pdt=1;
        int sum=0;
        int org=n;

        while(n){
            int dig=n%10;
            sum+=dig;
            pdt*=dig;
            n/=10;
        }
        return org%(sum + pdt)==0;
    }
};
```

- `int pdt = 1; int sum = 0;` — identity elements for multiplication (`1`) and addition (`0`).
- `int org = n;` — saves the original number since `n /= 10` destroys `n` during the loop.
- `while (n)` — peels off one base-10 digit per iteration until all digits are processed.
- `return org % (sum + pdt) == 0;` — checks divisibility against the sum of both values.

## I. Complexity Analysis

- **Time Complexity:** `O(log10 n)` — the number of loop iterations equals the number of decimal digits of `n` (at most `7` iterations for `n = 10^6`).
- **Space Complexity:** `O(1)` — uses only a fixed set of integer variables.

## J. Key Learnings

- **Main DSA concept:** Base-10 digit extraction with modulo and integer division.
- **Key observation:** Any time a problem mutates `n` to inspect its digits, copy `n` to `org` before the loop.
- **Common mistakes:**
  - Initializing `pdt = 0` instead of `pdt = 1` (making the product always `0`).
  - Checking `n % (sum + pdt) == 0` instead of `org % (sum + pdt) == 0` (since `n` is `0` after the loop, `0 % anything == 0` would always return `true`!).
  - Forgetting that a digit `0` makes `pdt = 0` (here that's still valid and never divides by zero because `sum >= 1`).
- **When to reuse this pattern:** Digit-sum/product problems (Subtract the Product and Sum of Digits, Harshad Number, Happy Number, Self Dividing Numbers).
- **Similar problems:** Subtract the Product and Sum of Digits of an Integer (LeetCode 1281), Harshad Number (LeetCode 3099), Self Dividing Numbers (LeetCode 728).
