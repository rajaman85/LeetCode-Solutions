# 50. Pow(x, n)

## A. Problem Overview

- **Problem Number:** 50
- **Title:** Pow(x, n)
- **Difficulty:** Medium
- **Topics & Patterns:** Math, Recursion
- **LeetCode URL:** [https://leetcode.com/problems/powx-n/](https://leetcode.com/problems/powx-n/)
- **C++ Solution:** [./0050-powx-n.cpp](./0050-powx-n.cpp)

## B. Understand the Problem

- **What is given?** A floating-point base `x` (`-100.0 < x < 100.0`) and a signed 32-bit integer exponent `n` (`-2^31 <= n <= 2^31 - 1`).
- **What do we need to find?** `x^n` (i.e. `x` raised to the power `n`).
- **Important conditions:**
  - `n` can be positive, zero, or **negative** (including `INT_MIN = -2147483648`).
  - Either `x != 0` or `n > 0`.
  - The result fits in `[-10^4, 10^4]`.
- **Expected output:** A `double` equal to `x^n`.

## C. Examples

**Example 1:**

- **Input:** `x = 2.00000, n = 10`
- **Output:** `1024.00000`
- **Explanation:** `2^10 = 1024`.

**Example 2:**

- **Input:** `x = 2.10000, n = 3`
- **Output:** `9.26100`
- **Explanation:** `2.1 * 2.1 * 2.1 = 9.261`.

**Example 3:**

- **Input:** `x = 2.00000, n = -2`
- **Output:** `0.25000`
- **Explanation:** `2^(-2) = 1/2^(2) = 1/4 = 0.25`.

**Constraints:**

- `-100.0 < x < 100.0`
- `-2^(31) <= n <= 2^(31) - 1`
- `n` is an integer.
- Either `x` is not zero or `n > 0`.
- `-10^(4) <= x^(n) <= 10^(4)`

## D. Brute Force Approach

Multiply `ans` by `x` in a loop `|n|` times, and take `1.0 / ans` if `n < 0`.

- **Time Complexity:** `O(|n|)` — up to `2.14 * 10^9` multiplications when `n = INT_MIN`, causing Time Limit Exceeded (TLE).
- **Space Complexity:** `O(1)`.
- **Why optimize?** Repeated squaring slashes 2 billion multiplications down to at most **31** iterations!

## E. Optimized Approach

The submitted solution uses **iterative binary exponentiation** (exponentiation by squaring) with a `long long` exponent.

- **Main observation:** Write the exponent `power` in binary. For example, `10 = (1010)_2 = 8 + 2`, so:
  - `x^10 = x^8 * x^2`.
  - As we scan bits from least significant to most significant (`power >>= 1`), we keep squaring the base `x` (`x^1 -> x^2 -> x^4 -> x^8 -> ...`). Whenever the current lowest bit is `1` (`power & 1`), we multiply `ans` by the current `x`!
- **Handling `INT_MIN` safely:** Negating `int n = -2147483648` overflows a 32-bit signed integer. Promoting it to `long long power = n;` *before* negating ensures `power = 2147483648` without undefined behavior.
- **Nice subtle guard:** `if (power > 1) x *= x;` skips the final unnecessary squaring once the last bit is processed, avoiding redundant floating-point work or spurious overflow on `x * x`.
- **Subtle floating-point note:** For `n = INT_MIN` and `x = 2.0`, `ans` computes `2^2147483648` which overflows `double` to `inf`, and `1.0 / inf` evaluates to `0.0` (the right rounded result!). Setting `x = 1.0 / x` upfront for negative `n` avoids intermediate `inf` when `|x| > 1`, though for LeetCode's constraints both produce the exact same answer (note `-10^4 <= x^n <= 10^4` ensures `|x|` cannot be tiny with huge negative `n`).
- **Base-case shortcuts:** `n == 0 || x == 1.0` returns `1.0`, `x == 0.0` returns `0.0`, and `x == -1.0` returns `-1.0` for odd `n` or `1.0` for even `n` (in C++, `n & 1` works even for negative two's-complement integers, returning `1` for odd and `0` for even!).

## F. Step-by-Step Dry Run

Trace on Example 1: `x = 2.0, n = 10` (`power = 10 = 1010_2`).

| Iter | `power` (dec / bin) | `power & 1` | `ans` after | `power > 1`? -> `x` after | `power >>= 1` |
|-----:|---------------------|------------:|------------:|---------------------------|--------------:|
| 1 | `10` (`1010`) | `0` | `1.0` | Yes -> `4.0` | `5` (`101`) |
| 2 | `5` (`101`) | `1` | `4.0` | Yes -> `16.0` | `2` (`10`) |
| 3 | `2` (`10`) | `0` | `4.0` | Yes -> `256.0` | `1` (`1`) |
| 4 | `1` (`1`) | `1` | `1024.0` | No (skip square) | `0` |

Loop ends (`power == 0`). `n < 0` is false -> returns `1024.0`.
(Notice `ans = 2^2 * 2^8 = 4 * 256 = 1024`, computed in just **4** iterations instead of 10!)

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: x, n"] --> B["Handle fast cases: n==0, x==1, x==0, x==-1"]
    B --> C["long long power = n; if power < 0 then power = -power"]
    C --> D["ans = 1.0"]
    D --> E{"power > 0?"}
    E -- "Yes" --> F{"power & 1 (odd)?"}
    F -- "Yes" --> G["ans *= x"]
    F -- "No" --> H["Skip multiply"]
    G --> H
    H --> I{"power > 1?"}
    I -- "Yes" --> J["x *= x"]
    I -- "No" --> K["power >>= 1"]
    J --> K
    K --> E
    E -- "No" --> L{"n < 0?"}
    L -- "Yes" --> M["Return 1.0 / ans"]
    L -- "No" --> N["Return ans"]
```

Each iteration inspects one binary bit of `power` and squares `x` to match the next power of 2.

## H. C++ Solution

```cpp
/*
 * Problem: 50. Pow(x, n)
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Iterative binary exponentiation using long long exponent
 * Time Complexity: O(log |n|)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/powx-n/
 */

class Solution {
public:
    double myPow(double x, int n) {
        if (n == 0 || x == 1.0) return 1.0;
        if (x == 0.0) return 0.0;
        if (x == -1.0) return (n & 1) ? -1.0 : 1.0;

        long long power = n;
        if (power < 0) {
            power = -power;
        }

        double ans = 1.0;
        while (power > 0) {
            if (power & 1) {
                ans *= x;
            }
            if (power > 1) {
                x *= x;
            }
            power >>= 1;
        }

        return (n < 0) ? (1.0 / ans) : ans;
    }
};
```

**Code Walkthrough:**

- Early exits immediately handle trivial bases (`1`, `0`, `-1`) and exponent `0`.
- `long long power = n;` guarantees `-power` won't overflow when `n == INT_MIN`.
- Inside the loop, `power & 1` checks whether the current bit is `1`; if so, `ans *= x` folds the current power of `x` into the product.
- `if (power > 1) x *= x;` advances `x` to the next squared power only if more bits remain.
- `power >>= 1` shifts to the next bit, and the final ternary inverts `ans` if the original `n` was negative.

## I. Complexity Analysis

- **Time Complexity:** `O(log |n|)`
  - `power` is halved every iteration (`power >>= 1`), taking at most `32` iterations even for `n = -2^31`.
- **Space Complexity:** `O(1)` — iterative loop uses only a handful of scalar variables (better than recursive binary exponentiation's `O(log |n|)` call stack).

## J. Key Learnings

- **Main DSA Concept:** **Binary exponentiation** (fast power) — decomposing an exponent into powers of 2.
- **Key Observation:** Always widen `int n` to `long long` before negating when `INT_MIN` is inside the constraints.
- **Common Mistakes:**
  - Doing `n = -n;` as an `int`, causing signed overflow UB when `n = -2147483648`.
  - Checking `n == INT_MIN` poorly instead of promoting to `long long`.
  - Writing `O(n)` multiplication loop (TLE).
- **When to Reuse This Pattern:** Modular exponentiation (`a^b % mod`), matrix exponentiation for linear recurrences (e.g. Fibonacci in `O(log n)`), and any repeated associative operation.
- **Similar Problems:**
  - [Sqrt(x)](https://leetcode.com/problems/sqrtx/) (Easy)
  - [Super Pow](https://leetcode.com/problems/super-pow/) (Medium)
  - [Count Collisions of Monkeys on a Polygon](https://leetcode.com/problems/count-collisions-of-monkeys-on-a-polygon/) (Medium)
