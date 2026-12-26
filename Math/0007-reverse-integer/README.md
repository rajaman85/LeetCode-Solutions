# 7. Reverse Integer

## A. Problem Overview

- **Problem Number:** 7
- **Title:** Reverse Integer
- **Difficulty:** Medium
- **Topics & Patterns:** Math
- **LeetCode URL:** [https://leetcode.com/problems/reverse-integer/](https://leetcode.com/problems/reverse-integer/)
- **C++ Solution:** [./0007-reverse-integer.cpp](./0007-reverse-integer.cpp)

## B. Understand the Problem

- **What is given?** A signed 32-bit integer `x` in the range `[-2^31, 2^31 - 1]` (i.e. `[-2147483648, 2147483647]`).
- **What do we need to find?** The integer obtained by reversing the decimal digits of `x` while preserving its sign.
- **Important conditions:**
  - If reversing `x` overflows the signed 32-bit integer range, return `0`.
  - **You may NOT use 64-bit integers** (`long`, `long long`, etc.).
  - Trailing zeros in `x` become leading zeros when reversed and are naturally dropped (e.g., `120 -> 21`).
- **Expected output:** A 32-bit signed `int`.

## C. Examples

**Example 1:**

- **Input:** `x = 123`
- **Output:** `321`
- **Explanation:** Reversing digits `1, 2, 3` gives `321`, which fits safely in 32-bit range.

**Example 2:**

- **Input:** `x = -123`
- **Output:** `-321`
- **Explanation:** Preserving the negative sign while reversing digits yields `-321`.

**Example 3:**

- **Input:** `x = 120`
- **Output:** `21`
- **Explanation:** Reversing `120` produces `021`, which simplifies to `21`.

**Constraints:**

- `-2^(31) <= x <= 2^(31) - 1`

## D. Brute Force Approach

Convert `x` to a string, reverse the digit portion (preserving `'-'` if negative), and compare lexicographically against `"2147483647"` or `"2147483648"` (or parse with overflow handling).

- **Time Complexity:** `O(log10 |x|)` (at most 10–11 characters).
- **Space Complexity:** `O(log10 |x|)` for the string representation.
- **Why optimize?** Converting to a string allocates extra memory and relies on string parsing/special-case handling for `'-'`. Doing it mathematically uses `O(1)` space and directly teaches exact 32-bit overflow prevention.

## E. Optimized Approach

The submitted solution **extracts digits from right to left using `% 10` and `/ 10`**, checking for 32-bit overflow **before** multiplying `ans` by 10.

- **Main observation:**
  - In C++ (C++11 and later), integer division truncates toward zero, so for a negative number like `-123`:
    - `-123 % 10 == -3`
    - `-123 / 10 == -12`
    This means the exact same loop handles both positive and negative numbers seamlessly — and never needs `abs(x)` (which would overflow on `INT_MIN = -2147483648`)!
- **Exact overflow check (no 64-bit types needed!):**
  - `INT_MAX = 2147483647`, so `INT_MAX / 10 = 214748364` and its last digit is `7`.
    - `ans * 10 + digit` overflows positively if `ans > INT_MAX / 10`, **or** `ans == INT_MAX / 10 && digit > 7`.
  - `INT_MIN = -2147483648`, so `INT_MIN / 10 = -214748364` and its last digit is `-8`.
    - `ans * 10 + digit` overflows negatively if `ans < INT_MIN / 10`, **or** `ans == INT_MIN / 10 && digit < -8`.
- **Why check *before* updating `ans`?** In C++, signed integer overflow is **undefined behavior**, so computing `ans = ans * 10 + digit` first and checking afterward is unsafe.

## F. Step-by-Step Dry Run

**Case 1: `x = -123`**

| Step | `x` (start) | `digit = x % 10` | `x /= 10` | Overflow check | `ans = ans * 10 + digit` |
|-----:|------------:|-----------------:|----------:|----------------|-------------------------:|
| 1 | `-123` | `-3` | `-12` | Safe (`ans = 0`) | `-3` |
| 2 | `-12` | `-2` | `-1` | Safe (`ans = -3`) | `-32` |
| 3 | `-1` | `-1` | `0` | Safe (`ans = -32`) | `-321` |
| End | `0` | — | — | Loop stops | Returns `-321` |

**Case 2 (Overflow): `x = 1534236469`**

| Step | `x` (start) | `digit` | `x /= 10` | `ans` before | Check vs `INT_MAX/10 = 214748364` | `ans` after |
|-----:|------------:|--------:|----------:|-------------:|-----------------------------------|------------:|
| 1..9 | `1534236469..1` | `9..5` | `153423646..0` | — | All safe | `964632435` |
| 10 | `1` | `1` | `0` | `964632435` | `964632435 > 214748364` -> Overflow! | Return `0` |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: int x, ans = 0"] --> B{"x != 0?"}
    B -- "No" --> C["Return ans"]
    B -- "Yes" --> D["digit = x % 10, x = x / 10"]
    D --> E{"ans > INT_MAX/10 or (ans == INT_MAX/10 and digit > 7)?"}
    E -- "Yes" --> F["Return 0 (positive overflow)"]
    E -- "No" --> G{"ans < INT_MIN/10 or (ans == INT_MIN/10 and digit < -8)?"}
    G -- "Yes" --> H["Return 0 (negative overflow)"]
    G -- "No" --> I["ans = ans * 10 + digit"]
    I --> B
```

Every iteration peels off the least significant digit and checks the exact 32-bit boundary *before* shifting `ans` left by one decimal place.

## H. C++ Solution

```cpp
/*
 * Problem: 7. Reverse Integer
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Extract digits iteratively with 32-bit overflow checks
 * Time Complexity: O(log10 |x|)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/reverse-integer/
 */

class Solution {
public:
    int reverse(int x) {
        int ans = 0;

        while (x != 0) {
            int digit = x % 10;
            x /= 10;

            if (ans > INT_MAX / 10 ||
                (ans == INT_MAX / 10 && digit > 7)) {
                return 0;
            }

            if (ans < INT_MIN / 10 ||
                (ans == INT_MIN / 10 && digit < -8)) {
                return 0;
            }

            ans = ans * 10 + digit;
        }

        return ans;
    }
};
```

**Code Walkthrough:**

- `digit = x % 10` captures the last digit (including its negative sign when `x < 0`).
- `x /= 10` removes that last digit by truncating toward zero.
- The two `if` guards prevent undefined behavior from 32-bit signed overflow using exact bounds derived from `INT_MAX = 2147483647` and `INT_MIN = -2147483648`.
- `ans = ans * 10 + digit` is guaranteed safe once both checks pass.

## I. Complexity Analysis

- **Time Complexity:** `O(log10 |x|)`
  - Each iteration removes one decimal digit of `x`, so the loop executes at most 10 times for any 32-bit integer (effectively `O(1)` for fixed 32-bit width).
- **Space Complexity:** `O(1)` — only integer variables `ans` and `digit` are used.

## J. Key Learnings

- **Main DSA Concept:** Digit extraction/reconstruction with **pre-emptive overflow checking**.
- **Key Observation:** Check `ans > INT_MAX / 10` (and boundary digit `7`) *before* multiplying by 10 so you never trigger signed integer overflow or need 64-bit integers.
- **Common Mistakes:**
  - Calling `x = abs(x)` or `x = -x` for negative inputs, which overflows when `x == INT_MIN` (`-2147483648`).
  - Using `long long` when the problem explicitly forbids 64-bit integers.
  - Using `digit > 8` or `digit < -7` (swapping the last digits of `INT_MAX` and `INT_MIN`).
- **When to Reuse This Pattern:** Parsing integers (`atoi`), reversing numbers, palindrome numbers, or any base-10 arithmetic under strict integer bit-width limits.
- **Similar Problems:**
  - [String to Integer (atoi)](https://leetcode.com/problems/string-to-integer-atoi/) (Medium)
  - [Reverse Bits](https://leetcode.com/problems/reverse-bits/) (Easy)
  - [A Number After a Double Reversal](https://leetcode.com/problems/a-number-after-a-double-reversal/) (Easy)
  - [Count Number of Distinct Integers After Reverse Operations](https://leetcode.com/problems/count-number-of-distinct-integers-after-reverse-operations/) (Medium)
