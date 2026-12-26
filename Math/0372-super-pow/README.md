# 372. Super Pow

## A. Problem Overview

- **Problem Number:** 372
- **Title:** Super Pow
- **Difficulty:** Medium
- **Topics & Patterns:** Math, Divide and Conquer, Euler's Totient Function, Euler's Theorem
- **LeetCode URL:** [https://leetcode.com/problems/super-pow/](https://leetcode.com/problems/super-pow/)
- **C++ Solution:** [./0372-super-pow.cpp](./0372-super-pow.cpp)

## B. Understand the Problem

- **What is given?**
  - A positive integer `a` (`1 <= a <= 2^31 - 1`).
  - An extremely large positive integer `b` represented as a vector of decimal digits (length up to `2000`, no leading zeros).
- **What do we need to find?** `a^b mod 1337`.
- **Important conditions:**
  - `b` can have up to **2000 digits** — nowhere near fitting in any primitive integer type (not even `__int128`!).
  - Return the remainder modulo `1337`.
- **Expected output:** An integer in `[0, 1336]`.

## C. Examples

**Example 1:**

- **Input:** `a = 2, b = [3]`
- **Output:** `8`
- **Explanation:** The array `b = [3]` represents the exponent `3`. Therefore, `a^(3) = 2^(3) = 8`, so the result is `8`.

**Example 2:**

- **Input:** `a = 2, b = [1,0]`
- **Output:** `1024`
- **Explanation:** The array `b = [1, 0]` represents the exponent `10`. Therefore, `a^(10) = 2^(10) = 1024`, so the result is `1024`.

**Example 3:**

- **Input:** `a = 1, b = [4,3,3,8,5,2]`
- **Output:** `1`
- **Explanation:** The array `b = [4, 3, 3, 8, 5, 2]` represents a positive exponent. Since `a = 1`, any positive power of `1` is `1`. Therefore, the result is `1`.

**Constraints:**

- `1 <= a <= 2^(31) - 1`
- `1 <= b.length <= 2000`
- `0 <= b[i] <= 9`
- `b` does not contain leading zeros.

## D. Brute Force Approach

Trying to convert `b` into an integer overflows immediately, and multiplying `a` by itself `b` times is completely astronomical (`10^2000` iterations!). So there is no feasible direct brute-force approach beyond simulating arbitrary-precision exponentiation.

## E. Optimized Approach

The submitted solution uses **recursive divide-and-conquer modular exponentiation** peeling off one decimal digit from `b` at a time.

- **Main observation (base-10 exponent rule):**
  - Any number represented by digits `[d_0, d_1, ..., d_{k-1}, last]` equals `10 * rest + last`.
  - Using exponent laws and modular arithmetic:
    `a^(10 * rest + last) mod 1337 = ((a^rest mod 1337)^10 * (a^last mod 1337)) mod 1337`
  - Every exponent passed to our helper `power(base, exp)` is at most **`10`** (either `10` or a single digit `0..9`), so `power` finishes in at most **4 loop iterations**!
- **Modular arithmetic safety:**
  - `mod = 1337`, so the maximum product of two reduced numbers is `1336 * 1336 = 1,784,896`, which easily fits in a 32-bit signed `int` without overflow.
  - Calling `a %= mod;` at the start of `power()` guarantees large inputs like `a = 2^31 - 1` never overflow when squared!
- **Code caveats & alternatives:**
  1. **Input mutation:** `b.pop_back()` mutates the caller's vector `b` in place.
  2. **Space optimization:** Scanning `b` iteratively left-to-right (`ans = power(ans, 10) * power(a, digit) % mod`) achieves **`O(1)` extra space** and leaves `b` unmodified!
  3. **Euler's theorem note:** Since `1337 = 7 * 191`, `φ(1337) = 6 * 190 = 1140`. When `gcd(a, 1337) == 1`, you can reduce `b` mod `1140` first, though this recursive digit-by-digit method works cleanly **even when `gcd(a, 1337) != 1`**!

## F. Step-by-Step Dry Run

**Trace on Example 2: `a = 2, b = [1, 0]`**

| Call Depth | `b` at entry | `last` | Recursive call result | `power(rec, 10)` | `power(a, last)` | Returned `(p1 * p2) % 1337` |
|-----------:|--------------|--------|----------------------:|-----------------:|-----------------:|----------------------------:|
| 1 | `[1, 0]` | `0` | `superPow(2, [1]) = 2` | `power(2, 10) = 1024` | `power(2, 0) = 1` | `(1024 * 1) % 1337 = 1024` |
| 2 | `[1]` | `1` | `superPow(2, []) = 1` | `power(1, 10) = 1` | `power(2, 1) = 2` | `(1 * 2) % 1337 = 2` |
| 3 | `[]` | — | Base case | — | — | `1` |

Output: `1024`. Matches Example 2!

**Quick extra check (`a = 2, b = [1, 2]`, i.e. `2^12 mod 1337`):**
- `superPow(2, [1]) = 2`
- `power(2, 10) = 1024`, `power(2, 2) = 4`
- `(1024 * 4) % 1337 = 4096 % 1337 = 4096 - 3 * 1337 = 85`. Exact!

## G. Visual Explanation

```mermaid
flowchart TD
    A["superPow(a, b)"] --> B{"b.empty()?"}
    B -- "Yes" --> C["Return 1"]
    B -- "No" --> D["last = b.back(); b.pop_back()"]
    D --> E["part1 = power(superPow(a, b), 10)"]
    E --> F["part2 = power(a, last)"]
    F --> G["Return (part1 * part2) % 1337"]
```

Each recursive frame peels off one decimal digit from the right, raises the prefix result to the 10th power, and multiplies by `a^last`, all modulo `1337`.

## H. C++ Solution

```cpp
/*
 * Problem: 372. Super Pow
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Recursive divide-and-conquer modular exponentiation (mod 1337)
 * Time Complexity: O(len(b))
 * Space Complexity: O(len(b))
 * Link: https://leetcode.com/problems/super-pow/
 */

class Solution {
public:
    int mod = 1337;

    int power(int a, int b) {
        int ans = 1;
        a %= mod;

        while (b > 0) {
            if (b & 1)
                ans = ans * a % mod;

            a = a * a % mod;
            b >>= 1;
        }

        return ans;
    }

    int superPow(int a, vector<int>& b) {
        if (b.empty()) return 1;

        int last = b.back();
        b.pop_back();

        return power(superPow(a, b), 10) * power(a, last) % mod;
    }
};
```

**Code Walkthrough:**

- `power(int a, int b)` implements iterative binary exponentiation modulo `1337`. Taking `a %= mod` immediately prevents overflow when `a` is as large as `2^31 - 1`.
- `superPow` uses `if (b.empty()) return 1;` as the base case (`a^0 = 1`).
- Popping `last = b.back()` splits `b` into `prefix` and `last`, applying `a^(10 * prefix + last) = (a^prefix)^10 * a^last (mod 1337)`.

## I. Complexity Analysis

- **Time Complexity:** `O(len(b))`
  - There are `len(b)` recursive calls (at most `2000`).
  - Each call invokes `power(..., 10)` and `power(a, last)` where `last <= 9`; binary exponentiation with exponent `<= 10` performs at most 4 iterations (`O(1)`).
  - Total: `O(len(b))`.
- **Space Complexity:** `O(len(b))` for the recursion call stack (up to `2000` frames). An iterative left-to-right loop reduces this to `O(1)`.

## J. Key Learnings

- **Main DSA Concept:** **Modular Arithmetic** + **Divide-and-Conquer Binary Exponentiation** over digit-array exponents.
- **Key Observation:** `(a * b) % m = ((a % m) * (b % m)) % m` and `a^(10*k + d) = (a^k)^10 * a^d` let us handle arbitrarily huge exponents one digit at a time.
- **Common Mistakes:**
  - Forgetting `a %= mod` before computing `a * a`, causing 32-bit overflow when `a` is near `INT_MAX`.
  - Taking modulo of the exponent `b` by `1337` instead of `φ(1337) = 1140` (wrong modular law!).
  - Mutating `b` with `pop_back()` without realizing the caller's vector is emptied.
- **When to Reuse This Pattern:** Any problem computing `base^huge_exponent mod m`, especially when the modulus `m` isn't prime or `gcd(base, m)` isn't guaranteed to be `1`.
- **Similar Problems:**
  - [Pow(x, n)](https://leetcode.com/problems/powx-n/) (Medium)
