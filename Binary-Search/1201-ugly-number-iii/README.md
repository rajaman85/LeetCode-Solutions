## A. Problem Overview

- **Problem:** 1201. Ugly Number III
- **Difficulty:** Medium
- **Topics & Patterns:** Math, Binary Search (Binary Search on Answer), Combinatorics, Number Theory, LCM / GCD, Inclusion-Exclusion Principle
- **LeetCode URL:** [Ugly Number III](https://leetcode.com/problems/ugly-number-iii/)
- **Solution File:** [1201-ugly-number-iii.cpp](./1201-ugly-number-iii.cpp)
- **Interactive Visualization:** [visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** Four positive integers `n`, `a`, `b`, and `c`. Here, an **ugly number** is defined as any positive integer divisible by **`a`, `b`, or `c`**. *(Note: unlike Ugly Number I/II, `a`, `b`, `c` do not have to be 2, 3, 5 — and divisibility means "at least one of `a`, `b`, `c` divides `x`", not "only prime factors `a`, `b`, `c`".)*
- **What do we need to find?** The `n`-th smallest positive ugly number.
- **Key conditions / constraints:**
  - `1 <= n, a, b, c <= 10^9`
  - `1 <= a * b * c <= 10^18`
  - Guaranteed that the answer lies in `[1, 2 * 10^9]`.
- **Expected output:** A single 32-bit integer — the `n`-th ugly number.

## C. Examples

Official examples from LeetCode:

Example 1:

```
Input: n = 3, a = 2, b = 3, c = 5
Output: 4
Explanation: The ugly numbers are 2, 3, 4, 5, 6, 8, 9, 10... The 3rd is 4.
```

*Why:* Numbers divisible by `2`, `3`, or `5` in order are `2, 3, 4, ...`; the 3rd is `4`.

Example 2:

```
Input: n = 4, a = 2, b = 3, c = 4
Output: 6
Explanation: The ugly numbers are 2, 3, 4, 6, 8, 9, 10, 12... The 4th is 6.
```

*Why:* Notice `4` is divisible by both `2` and `4` — it is counted **only once**!

Example 3:

```
Input: n = 5, a = 2, b = 11, c = 13
Output: 10
Explanation: The ugly numbers are 2, 4, 6, 8, 10, 11, 12, 13... The 5th is 10.
```

*Why:* All five numbers `2, 4, 6, 8, 10` are multiples of `2` and occur before `11`.

## D. Brute Force Approach

Check integers `x = 1, 2, 3, ...` one by one. Increment a counter whenever `x % a == 0 || x % b == 0 || x % c == 0`, and return `x` when the counter reaches `n`. (A 3-pointer merge of multiples of `a`, `b`, `c` takes `O(n)`.)

- **Time Complexity:** `O(ans)` for brute force, or `O(n)` with a 3-pointer merge.
- **Space Complexity:** `O(1)`.
- **Why optimize?** With `n` up to `10^9` and answers up to `2 * 10^9`, even an `O(n)` merge times out immediately.

## E. Optimized Approach

- **Main observation:** Define `count(x)` as the number of positive integers `<= x` divisible by `a`, `b`, or `c`. As `x` increases, `count(x)` is **monotonically non-decreasing**! So we can **binary search on the answer** in `[1, 2 * 10^9]` for the smallest `x` such that `count(x) >= n`.
- **Counting with the Inclusion-Exclusion Principle:**
  - The number of multiples of `d` in `[1..x]` is `floor(x / d)`.
  - Simply adding `x/a + x/b + x/c` double-counts numbers divisible by two of them (like `6` for `a=2, b=3`).
  - Subtracting pairwise overlaps `x/lcm(a,b) + x/lcm(b,c) + x/lcm(a,c)` fixes pairs, but removes numbers divisible by all three **three times** (added 3, subtracted 3 -> 0 times!).
  - Add back `x/lcm(a,b,c)` so triple multiples are counted exactly once:
    `count(x) = x/a + x/b + x/c - x/ab - x/bc - x/ac + x/abc`
- **Overflow protection:** Compute `lcm(x, y) = (x / gcd(x, y)) * y` using division before multiplication, and the submitted code uses `__int128` as an extra safeguard against intermediate multiplication overflow.
- **Why `low` is guaranteed to be ugly:** Just like in LC 378, `count(x)` only jumps at numbers divisible by `a`, `b`, or `c`. The *smallest* `x` with `count(x) >= n` must have `count(x) > count(x - 1)`, so `x` is guaranteed to be the exact `n`-th ugly number!

## F. Step-by-Step Dry Run

Trace on **Example 1**: `n = 3, a = 2, b = 3, c = 5`.
- Precomputed LCMs: `ab = lcm(2, 3) = 6`, `bc = lcm(3, 5) = 15`, `ac = lcm(2, 5) = 10`, `abc = lcm(6, 5) = 30`.
- Search range starts at `low = 1, high = 2,000,000,000` (31 iterations total). Key milestones:

| Step | `low` | `high` | `mid` | `m/2 + m/3 + m/5 - m/6 - m/15 - m/10 + m/30` | `count` | `>= 3`? | Action |
| :---: | :---: | :---: | :---: | :--- | :---: | :---: | :--- |
| 1 | 1 | 2,000,000,000 | 1,000,000,000 | `500M+333.3M+200M-166.7M-66.7M-100M+33.3M` | 733,333,334 | Yes | `high = 1,000,000,000` |
| ... | ... | ... | ... | *(halves each step)* | ... | Yes | ... |
| 26 | 1 | 60 | 30 | `15 + 10 + 6 - 5 - 2 - 3 + 1` | 22 | Yes | `high = 30` |
| 27 | 1 | 30 | 15 | `7 + 5 + 3 - 2 - 1 - 1 + 0` | 11 | Yes | `high = 15` |
| 28 | 1 | 15 | 8 | `4 + 2 + 1 - 1 - 0 - 0 + 0` | 6 | Yes | `high = 8` |
| 29 | 1 | 8 | 4 | `2 + 1 + 0 - 0 - 0 - 0 + 0` | 3 | Yes | `high = 4` |
| 30 | 1 | 4 | 2 | `1 + 0 + 0 - 0 - 0 - 0 + 0` | 1 | No | `low = 3` |
| 31 | 3 | 4 | 3 | `1 + 1 + 0 - 0 - 0 - 0 + 0` | 2 | No | `low = 4` |
| End | 4 | 4 | — | — | — | — | Return **`4`** |

*(Exact values in step 1: `500000000 + 333333333 + 200000000 - 166666666 - 66666666 - 100000000 + 33333333 = 733333334`.)*

## G. Visual Explanation

[Open interactive visualization](./visualization.html)

```mermaid
flowchart TD
    A["Precompute ab = lcm(a,b), bc = lcm(b,c), ac = lcm(a,c), abc = lcm(ab,c)"] --> B["low = 1, high = 2000000000"]
    B --> C{"low < high?"}
    C -- "No" --> G["Return low"]
    C -- "Yes" --> D["mid = low + (high - low) / 2"]
    D --> E["count = mid/a + mid/b + mid/c - mid/ab - mid/bc - mid/ac + mid/abc"]
    E --> F{"count >= n?"}
    F -- "Yes" --> H["high = mid"]
    F -- "No" --> I["low = mid + 1"]
    H --> C
    I --> C
```

*Walkthrough:* After precomputing the four LCMs once, each binary search iteration evaluates the inclusion-exclusion formula in `O(1)` time to decide whether `mid` already covers at least `n` ugly numbers, converging to the exact `n`-th ugly number in 31 iterations.

## H. C++ Solution

```cpp
/*
 * Problem: 1201. Ugly Number III
 * Difficulty: Medium
 * Primary Topic: Binary Search
 * Approach: Binary search on answer with inclusion-exclusion using __int128 LCM
 * Time Complexity: O(log M)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/ugly-number-iii/
 */

class Solution {
public:
    long long lcm(long long a, long long b) {
        return (__int128)a / gcd(a, b) * b;
    }

    long long gcd(long long a, long long b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(a, b);
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);
        __int128 abc = (__int128)ab / gcd(ab, c) * c;

        long long low = 1, high = 2000000000LL;

        while (low < high) {
            long long mid = low + (high - low) / 2;

            long long count = mid / a + mid / b + mid / c
                            - mid / ab - mid / bc - mid / ac
                            + (long long)(mid / abc);

            if (count >= n)
                high = mid;
            else
                low = mid + 1;
        }

        return low;
    }
};
```

**Key blocks explained:**
- `gcd` and `lcm` compute least common multiples using Euclidean GCD. Under the constraint `a * b * c <= 10^18`, all four LCMs actually fit in signed 64-bit `long long`, and `__int128` adds extra overflow protection.
  - *Portability note:* `__int128` is a GCC/Clang extension on 64-bit systems (not standard ISO C++ and unavailable on MSVC). Using `long long` with `a / gcd(a, b) * b` (or clamping LCMs to `high + 1`) works portably everywhere.
- `long long low = 1, high = 2000000000LL;` prevents overflow in `mid` calculation and covers the entire guaranteed answer range `[1, 2 * 10^9]`.
- `mid / a + mid / b + mid / c` can reach up to `6 * 10^9`, which overflows 32-bit `int` — using `long long` for `count` is essential!

## I. Complexity Analysis

- **Time Complexity:** `O(log M + log(max(a, b, c)))` — Computing the 4 LCMs takes `O(log(max(a, b, c)))` using Euclidean GCD; the binary search runs over `M = 2 * 10^9`, taking at most `31` iterations of `O(1)` arithmetic. Effectively `O(log M)` constant-bounded work!
- **Space Complexity:** `O(1)` working variables (strictly speaking, the recursive `gcd` call uses `O(log(min(a, b, c)))` stack depth — tiny, at most ~45 frames — or `O(1)` if written iteratively or with `std::gcd`).

## J. Key Learnings

- **Main DSA concept:** Binary search on the answer combined with the Inclusion-Exclusion Principle and GCD/LCM.
- **Key observation:** Even when generating elements in order is prohibitively slow (`n = 10^9`), *counting* how many valid elements exist `<= x` takes `O(1)` using inclusion-exclusion!
- **Common mistakes:**
  - Using `int` for `mid`, `low + high`, or `count` (overflows when `high = 2 * 10^9`).
  - Multiplying `a * b / gcd(a, b)` instead of dividing first `a / gcd(a, b) * b`.
  - Confusing this problem with Ugly Number II (where numbers only have prime factors 2, 3, 5).
  - Forgetting to add back `+ mid / abc` in inclusion-exclusion.
- **When to reuse this pattern:** "Find the `n`-th number divisible by any of `{a, b, c}`" (e.g., LeetCode 878 Nth Magical Number) or any problem where `count(<= x)` is easy and monotonic.
- **Similar problems:**
  - [Ugly Number II](https://leetcode.com/problems/ugly-number-ii/) (Medium)
  - Related: Nth Magical Number (LC 878, Hard), Kth Smallest Number in Multiplication Table (LC 668, Hard)
