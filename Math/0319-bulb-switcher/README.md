# 319. Bulb Switcher

## A. Problem Overview

- **Problem Number:** 319
- **Title:** Bulb Switcher
- **Difficulty:** Medium
- **Topics & Patterns:** Math, Brainteaser
- **LeetCode URL:** [https://leetcode.com/problems/bulb-switcher/](https://leetcode.com/problems/bulb-switcher/)
- **C++ Solution:** [./0319-bulb-switcher.cpp](./0319-bulb-switcher.cpp)

## B. Understand the Problem

- **What is given?** An integer `n` (`0 <= n <= 10^9`) representing `n` light bulbs, all initially **off**, numbered `1` through `n`.
- **What happens?** We perform `n` rounds:
  - Round 1: toggle every 1st bulb (turns all on).
  - Round 2: toggle every 2nd bulb (`2, 4, 6, ...`).
  - Round `i`: toggle every `i`-th bulb (`i, 2i, 3i, ...`).
  - Round `n`: toggle only bulb `n`.
- **What do we need to find?** The number of bulbs that remain **on** after all `n` rounds.
- **Expected output:** An integer count of lit bulbs.

## C. Examples

**Example 1:**

- **Input:** `n = 3`
- **Output:** `1`
- **Explanation:** At first, the three bulbs are `[off, off, off]`. After the first round, the three bulbs are `[on, on, on]`. After the second round, the three bulbs are `[on, off, on]`. After the third round, the three bulbs are `[on, off, off]`. So you should return `1` because there is only one bulb that is on.

**Example 2:**

- **Input:** `n = 0`
- **Output:** `0`
- **Explanation:** With zero bulbs, zero bulbs are on.

**Example 3:**

- **Input:** `n = 1`
- **Output:** `1`
- **Explanation:** Bulb 1 is toggled on in round 1 and stays on.

**Constraints:**

- `0 <= n <= 10^(9)`

## D. Brute Force Approach

Create a boolean array `bulbs[n + 1]` initialized to `false`. For each round `i = 1..n`, flip `bulbs[j]` for all multiples `j = i, 2i, 3i, ... <= n`. Finally count how many are `true`.

- **Time Complexity:** `O(n log n)` (harmonic series `n/1 + n/2 + ... + n/n`) — far too slow when `n = 10^9`!
- **Space Complexity:** `O(n)` — ~1 GB of memory for `n = 10^9` (MLE).
- **Why optimize?** We can determine each bulb's final state purely from the number of its divisors — in `O(1)` time and space!

## E. Optimized Approach

The submitted solution returns **`floor(sqrt(n))`** via `return sqrt(n);`.

- **Main observation (Divisor Parity):**
  - Bulb `b` is toggled during round `i` **if and only if `i` divides `b`**.
  - Starting from **off**, bulb `b` ends **on** if and only if it is toggled an **odd** number of times — meaning `b` has an **odd number of positive divisors**.
- **When does a number have an odd number of divisors?**
  - Divisors normally come in distinct pairs `(d, b / d)`. For example, `12` has pairs `(1, 12), (2, 6), (3, 4)` -> 6 divisors (even -> OFF).
  - The *only* way a divisor doesn't have a distinct partner is when `d == b / d`, i.e. **`b = d^2` (a perfect square!)**. For example, `9` has pairs `(1, 9)` and `(3, 3)` -> 3 divisors (odd -> ON).
- **Counting perfect squares in `[1, n]`:**
  - The perfect squares `<= n` are `1^2, 2^2, 3^2, ..., k^2`, where `k` is the largest integer such that `k^2 <= n`.
  - That integer is precisely `k = floor(sqrt(n))`!
- **Floating-point precision note:** `std::sqrt(n)` returns a `double` that truncates to `int`. Since IEEE-754 `double` has 53 bits of significand precision (exact for integers up to `~9 * 10^15`), every `0 <= n <= 10^9` and its exact square root are represented with zero rounding error! (For values beyond `2^53`, integer `isqrt` via binary search would be safer.)

## F. Step-by-Step Dry Run

Verify bulb states for `n = 10`:

| Bulb `b` | Positive Divisors | # Divisors | Parity | Final State | Perfect Square? |
|---------:|-------------------|-----------:|--------|-------------|-----------------|
| 1 | `1` | 1 | Odd | **ON** | Yes (`1^2`) |
| 2 | `1, 2` | 2 | Even | off | No |
| 3 | `1, 3` | 2 | Even | off | No |
| 4 | `1, 2, 4` | 3 | Odd | **ON** | Yes (`2^2`) |
| 5 | `1, 5` | 2 | Even | off | No |
| 6 | `1, 2, 3, 6` | 4 | Even | off | No |
| 7 | `1, 7` | 2 | Even | off | No |
| 8 | `1, 2, 4, 8` | 4 | Even | off | No |
| 9 | `1, 3, 9` | 3 | Odd | **ON** | Yes (`3^2`) |
| 10 | `1, 2, 5, 10` | 4 | Even | off | No |

Lit bulbs: `{1, 4, 9}` -> count = `3`.
Formula check: `int(sqrt(10)) = int(3.162...) = 3`. Exact match!

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: n bulbs (0 <= n <= 10^9)"] --> B["Bulb b toggled once per positive divisor"]
    B --> C["Final state ON iff odd number of divisors"]
    C --> D["Odd divisor count iff b is a perfect square"]
    D --> E["Count squares in 1..n = floor(sqrt(n))"]
    E --> F["Return sqrt(n)"]
```

A simulation over a billion bulbs reduces cleanly to a single mathematical equivalence.

## H. C++ Solution

```cpp
/*
 * Problem: 319. Bulb Switcher
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Count perfect squares <= n via sqrt(n)
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/bulb-switcher/
 */

class Solution {
public:
    int bulbSwitch(int n) {
        return sqrt(n);
    }
};
```

**Code Walkthrough:**

- `sqrt(n)` computes the square root as a `double`.
- Returning it from an `int` function truncates the fractional part, yielding `floor(sqrt(n))` directly (exact for `0 <= n <= 10^9`, including `n = 0 -> 0` and `n = 1 -> 1`).

## I. Complexity Analysis

- **Time Complexity:** `O(1)` — hardware/library `sqrt` on a single 32-bit integer takes constant time.
- **Space Complexity:** `O(1)` — no auxiliary data structures.

## J. Key Learnings

- **Main DSA Concept:** **Number Theory — Divisor Pairing & Perfect Squares**.
- **Key Observation:** An integer has an odd number of positive divisors if and only if it is a perfect square.
- **Common Mistakes:**
  - Attempting to simulate up to `n = 10^9` (immediate TLE and MLE).
  - Forgetting `n = 0` edge case (handled cleanly here since `sqrt(0) == 0`).
  - Assuming `double` truncation of `sqrt` fails everywhere — it is exact for all 32-bit ints, though integer binary search is safer for 64-bit `long long` values exceeding `2^53`.
- **When to Reuse This Pattern:** Toggle/switch/lock problems where step `i` flips multiples of `i`, or any question asking about odd/even divisor counts.
- **Similar Problems:**
  - [Bulb Switcher II](https://leetcode.com/problems/bulb-switcher-ii/) (Medium)
  - [Minimum Number of K Consecutive Bit Flips](https://leetcode.com/problems/minimum-number-of-k-consecutive-bit-flips/) (Hard)
  - [Number of Times Binary String Is Prefix-Aligned](https://leetcode.com/problems/number-of-times-binary-string-is-prefix-aligned/) (Medium)
  - [Find the Pivot Integer](https://leetcode.com/problems/find-the-pivot-integer/) (Easy)
