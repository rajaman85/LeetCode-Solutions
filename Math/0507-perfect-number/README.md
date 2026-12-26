# 507. Perfect Number

## A. Problem Overview

- **Problem #:** 507
- **Title:** Perfect Number
- **Difficulty:** Easy
- **Topics & Patterns:** Math, Divisor Enumeration
- **LeetCode URL:** [https://leetcode.com/problems/perfect-number/](https://leetcode.com/problems/perfect-number/)
- **C++ Solution:** [0507-perfect-number.cpp](./0507-perfect-number.cpp)

## B. Understand the Problem

- **What is given?** A positive integer `num` (`1 <= num <= 10^8`).
- **What to find?** Whether `num` is a *perfect number*.
- **Conditions:** A perfect number equals the sum of all its *proper* positive divisors (positive integers that divide `num` evenly, excluding `num` itself).
- **Expected output?** Return `true` if `num` is a perfect number, and `false` otherwise.

## C. Examples

### Example 1

```text
Input: num = 28
Output: true
Explanation: 28 = 1 + 2 + 4 + 7 + 14
1, 2, 4, 7, and 14 are all divisors of 28.
```

All positive divisors of `28` less than `28` are `1, 2, 4, 7, 14`, and their sum equals `28`.

### Example 2

```text
Input: num = 7
Output: false
```

`7` is prime, so its only proper positive divisor is `1`. Since `1 != 7`, the answer is `false`.

### Constraints

- `1 <= num <= 10^(8)`

## D. Brute Force Approach

1. Handle `num <= 1` by returning `false`.
2. Loop `i` from `1` to `num / 2` (since no proper divisor exceeds `num / 2`).
3. Whenever `num % i == 0`, add `i` to `sum`.
4. Return `sum == num`.

- **Time Complexity:** `O(n)` — up to `5 * 10^7` iterations when `num = 10^8`.
- **Space Complexity:** `O(1)`.
- **Why optimize?** For `num` up to `10^8`, iterating all the way to `num / 2` is slow and unnecessary because divisors always come in pairs.

## E. Optimized Approach

- **Main observation:** Divisors come in pairs `(i, num / i)`. Whenever `i` divides `num` with `i <= sqrt(num)`, its partner `num / i` is also a divisor with `num / i >= sqrt(num)`.
- **Data structures:** Just two integer variables: `sum` (initialized to `1`, since `1` is always a proper divisor for `num > 1`) and loop counter `i` starting at `2`.
- **Why it works:** Checking `i` from `2` up to `sqrt(num)` finds every smaller factor and immediately adds its larger paired factor `num / i`, while excluding `num` itself (because we start `i` at `2` instead of `1`).
- **How to arrive at it:** Notice that for `28`, finding `2` gives `14` for free, and finding `4` gives `7` for free. You never need to check past `sqrt(28) ≈ 5.29`.
- **Beginner intuition:** Think of divisors as rectangle dimensions `(width, height)` with area `num`. Once `width` exceeds `height`, you are just seeing the same rectangles rotated.
- **Note / caveat on the submitted code:** When `num` is a perfect square (e.g., `4, 9, 16`), `i == num / i`, so adding both `i` and `num / i` without checking `if (i != num / i)` double-counts `sqrt(num)`. Adding that guard makes the divisor-sum routine strictly exact for all integers. (A mathematical fun fact: only finitely many even perfect numbers fit in `10^8` — `6, 28, 496, 8128, 33550336` — and no odd perfect number is known, which is why the double-count does not cause a false positive on LeetCode's tests.)

## F. Step-by-Step Dry Run

Trace with **Example 1:** `num = 28`. Initial check `num <= 1` is `false`. Set `sum = 1`.

| `i` | `i * i <= 28`? | `28 % i` | Divisors Added | `sum` |
| --- | --- | --- | --- | --- |
| init | — | — | `1` (proper divisor) | `1` |
| `2` | `4 <= 28` (yes) | `0` | `2` and `28 / 2 = 14` | `17` |
| `3` | `9 <= 28` (yes) | `1` | none | `17` |
| `4` | `16 <= 28` (yes) | `0` | `4` and `28 / 4 = 7` | `28` |
| `5` | `25 <= 28` (yes) | `3` | none | `28` |
| `6` | `36 <= 28` (no) | — | loop stops | `28` |

Final check: `sum == num` -> `28 == 28` -> returns **`true`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: num"] --> B{"num <= 1?"}
    B -- Yes --> C["Return false"]
    B -- No --> D["sum = 1, i = 2"]
    D --> E{"i * i <= num?"}
    E -- No --> H{"sum == num?"}
    E -- Yes --> F{"num % i == 0?"}
    F -- Yes --> G["sum += i + num / i"]
    F -- No --> I["i = i + 1"]
    G --> I
    I --> E
    H -- Yes --> J["Return true"]
    H -- No --> C
```

The flowchart shows how starting `sum` at `1` automatically excludes `num` itself from the divisor pairs, and how the loop stops as soon as `i * i > num`.

## H. C++ Solution

```cpp
/*
 * Problem: 507. Perfect Number
 * Difficulty: Easy
 * Primary Topic: Math
 * Approach: Sum divisor pairs iteratively up to sqrt(num)
 * Time Complexity: O(sqrt(n))
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/perfect-number/
 */

class Solution {
public:
    bool checkPerfectNumber(int num) {
        if(num<=1) return false;

        int sum=1;
        for(int i=2; i*i<=num;i++){
            if(num%i==0) {
                sum+=i;
                sum+=num/i;
            }



        }


        return sum==num;
    }

};
```

- `if (num <= 1) return false;` — `1` has no proper divisors (sum is `0 != 1`), and non-positive integers are never perfect.
- `int sum = 1;` — seeds the sum with `1` so the loop starts at `i = 2` and avoids accidentally adding `num / 1 = num`.
- `for (int i = 2; i * i <= num; i++)` — scans only up to `sqrt(num)` (at most `10,000` steps for `num = 10^8`, so `i * i` fits safely in 32-bit `int`).
- `sum += i; sum += num / i;` — adds both members of the divisor pair when `i` divides `num`. (Guard with `if (i != num / i)` if reusing this snippet for general divisor sums on perfect squares.)
- `return sum == num;` — compares the accumulated proper-divisor sum against `num`.

## I. Complexity Analysis

- **Time Complexity:** `O(sqrt(n))` — the loop runs while `i * i <= num`, performing at most `floor(sqrt(num)) - 1` constant-time modulo checks.
- **Space Complexity:** `O(1)` — only fixed integer variables (`sum`, `i`) are used regardless of `num`.

## J. Key Learnings

- **Main DSA concept:** Square-root divisor pairing.
- **Key observation:** Whenever `i | n`, `(n / i) | n`, cutting divisor enumeration from `O(n)` to `O(sqrt(n))`.
- **Common mistakes:**
  - Forgetting `num == 1` (if you initialize `sum = 1` without checking `num <= 1`, `checkPerfectNumber(1)` would wrongly return `true`).
  - Accidentally including `num` itself in the sum when starting the loop at `i = 1`.
  - Double-counting `sqrt(num)` for perfect squares when omitting `if (i != num / i)`.
  - Risking `i * i` integer overflow on inputs near `INT_MAX` (prefer `i <= num / i` in general code).
- **When to reuse this pattern:** Counting divisors, summing divisors, checking primality, and factoring integers up to `~10^12`.
- **Similar problems:** [Self Dividing Numbers](https://leetcode.com/problems/self-dividing-numbers/) (Easy).
