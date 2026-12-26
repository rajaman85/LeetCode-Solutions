# 8. String to Integer (atoi)

## A. Problem Overview

- **Problem Number:** 8
- **Title:** String to Integer (atoi)
- **Difficulty:** Medium
- **Topics & Patterns:** String, Simulation, Parsing, Overflow Handling
- **LeetCode Link:** [String to Integer (atoi)](https://leetcode.com/problems/string-to-integer-atoi/)
- **C++ Solution:** [0008-string-to-integer-atoi.cpp](./0008-string-to-integer-atoi.cpp)

## B. Understand the Problem

- **What is given?** A string `s` of length `0` to `200` containing English letters, digits (`'0'`–`'9'`), spaces `' '`, `'+'`, `'-'`, and `'.'`.
- **What do we need to find?** Parse `s` into a 32-bit signed integer manually following four ordered rules (without using `stoi`, `atoi`, etc.):
  1. **Whitespace:** Skip any leading `' '` spaces.
  2. **Signedness:** If the next character is `'-'` or `'+'`, record the sign and advance once. Otherwise assume positive (`+1`).
  3. **Conversion:** Read consecutive digit characters (`'0'`–`'9'`), naturally ignoring leading zeros, until a non-digit character or end of string. If zero digits are read, return `0`.
  4. **Rounding (Clamping):** If the result falls below `INT_MIN` (`-2^31 = -2147483648`), return `INT_MIN`. If it exceeds `INT_MAX` (`2^31 - 1 = 2147483647`), return `INT_MAX`.
- **Expected output:** The parsed (and clamped, if needed) 32-bit signed integer.

## C. Examples

### Example 1

```text
Input: s = "42"
Output: 42
Explanation:
Step 1: "42" (no characters read because there is no leading whitespace)
Step 2: "42" (no characters read because there is neither a '-' nor '+')
Step 3: "42" ("42" is read in)
```

### Example 2

```text
Input: s = " -042"
Output: -42
Explanation:
Step 1: "   -042" (leading whitespace is read and ignored)
Step 2: "   -042" ('-' is read, so the result should be negative)
Step 3: "   -042" ("042" is read in, leading zeros ignored in the result)
```

### Example 3

```text
Input: s = "1337c0d3"
Output: 1337
Explanation:
Step 1: "1337c0d3" (no characters read because there is no leading whitespace)
Step 2: "1337c0d3" (no characters read because there is neither a '-' nor '+')
Step 3: "1337c0d3" ("1337" is read in; reading stops because the next character is a non-digit)
```

### Example 4

```text
Input: s = "0-1"
Output: 0
Explanation:
Step 1: "0-1" (no characters read because there is no leading whitespace)
Step 2: "0-1" (no characters read because there is neither a '-' nor '+')
Step 3: "0-1" ("0" is read in; reading stops because the next character is a non-digit)
```

### Example 5

```text
Input: s = "words and 987"
Output: 0
Explanation:
Reading stops at the first non-digit character 'w'.
```

### Constraints

- `0 <= s.length <= 200`
- `s` consists of English letters (lower-case and upper-case), digits (`0` - `9`), `' '`, `'+'`, `'-'`, and `'.'`.

## D. Brute Force Approach

This is a **deterministic linear parsing problem**, so there is no distinct brute-force search algorithm that enumerates candidates. A naive implementation might extract the digit slice into a separate substring and try to convert it afterward, which adds `O(n)` extra space and still has to handle sign and 64-bit/arbitrary-length overflow carefully. Processing characters directly in one pass is both simpler and optimal.

## E. Optimized Approach

- **Main observation:** The four rules in the problem statement naturally partition the string from left to right into sequential phases controlled by a single index pointer `i`.
- **Data structures used:** None beyond scalar variables: `i`, `n`, `sign` (`1` or `-1`), and `long long ans`.
- **Why it works:**
  1. `while (i < n && s[i] == ' ') i++;` skips all leading spaces.
  2. `if (i < n && (s[i] == '+' || s[i] == '-'))` reads **at most one** sign character (so `"+-12"` correctly leaves `'-'` for step 3, where parsing stops and returns `0`).
  3. `while (i < n && isdigit(s[i]))` shifts previous digits left by multiplying by `10` and adds `s[i] - '0'`.
  4. Clamping runs **inside** the loop after every single digit. Because `ans` was previously `< INT_MAX`, the largest value `ans` can temporarily reach is roughly `INT_MAX * 10 + 9` (`~2.14 * 10^10`), which fits easily inside a 64-bit signed `long long` (`~9.22 * 10^18`).
- **Textbook/interview note:** If an interviewer forbids `long long` (strictly 32-bit `int` only), check `if (ans > (INT_MAX - digit) / 10)` *before* updating `ans`, returning `sign == 1 ? INT_MAX : INT_MIN`.
- **Subtle C++ portability note:** In `isdigit(s[i])`, passing a negative signed `char` is technically undefined behavior in C++. Under this problem's ASCII constraints every character is non-negative so it is safe, though `isdigit(static_cast<unsigned char>(s[i]))` is preferred in general code.

## F. Step-by-Step Dry Run

Trace on **Example 2:** `s = " -042"` (`n = 5`). Initially: `i = 0`, `ans = 0`, `sign = 1`.

| Step | Phase | `i` | `s[i]` | Action | `sign` | `ans` | `ans * sign` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | Whitespace | 0 | `' '` | Skip space, `i++` | 1 | 0 | 0 |
| 2 | Sign | 1 | `'-'` | Set `sign = -1`, `i++` | **-1** | 0 | 0 |
| 3 | Digit | 2 | `'0'` | `ans = 0 * 10 + 0 = 0`, not out of range, `i++` | -1 | 0 | 0 |
| 4 | Digit | 3 | `'4'` | `ans = 0 * 10 + 4 = 4`, not out of range, `i++` | -1 | **4** | -4 |
| 5 | Digit | 4 | `'2'` | `ans = 4 * 10 + 2 = 42`, not out of range, `i++` | -1 | **42** | -42 |
| 6 | Exit | 5 | end | `i == n`, loop ends; return `42 * -1` | -1 | 42 | **-42** |

Also verify clamping on `s = "-91283472332"`: after reading the 10th digit `'3'`, `ans = 9128347233`, `ans * sign = -9128347233 <= INT_MIN (-2147483648)`, so the function immediately returns **`-2147483648` (`INT_MIN`)** before reading the final `'2'`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: i = 0, ans = 0, sign = 1"] --> B["Skip leading spaces: while i < n and s[i] == ' '"]
    B --> C{"i < n and s[i] is '+' or '-'?"}
    C -- "Yes" --> D["Set sign = -1 if '-', then i++"]
    C -- "No" --> E["Keep sign = 1"]
    D --> F{"i < n and s[i] is a digit?"}
    E --> F
    F -- "Yes" --> G["ans = ans * 10 + (s[i] - '0')"]
    G --> H{"ans * sign >= INT_MAX?"}
    H -- "Yes" --> I["Return INT_MAX"]
    H -- "No" --> J{"ans * sign <= INT_MIN?"}
    J -- "Yes" --> K["Return INT_MIN"]
    J -- "No" --> L["i++"]
    L --> F
    F -- "No" --> M["Return ans * sign"]
```

Each phase strictly advances `i` without backtracking. Overflow is intercepted on the exact digit that reaches or crosses the 32-bit boundary, keeping `ans` tiny even for 200-digit inputs.

## H. C++ Solution

```cpp
/*
 * Problem: 8. String to Integer (atoi)
 * Difficulty: Medium
 * Primary Topic: Strings
 * Approach: Linear scan handling whitespace, sign, digits, and clamping
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/string-to-integer-atoi/
 */

class Solution {
public:
    int myAtoi(string s) {
        int i = 0, n = s.size();
        long long ans = 0;
        int sign = 1;

        while (i < n && s[i] == ' ') {
            i++;
        }

        if (i < n && (s[i] == '+' || s[i] == '-')) {
            if (s[i] == '-') sign = -1;
            i++;
        }

        while (i < n && isdigit(s[i])) {
            ans = ans * 10 + (s[i] - '0');

            if (ans * sign >= INT_MAX) return INT_MAX;
            if (ans * sign <= INT_MIN) return INT_MIN;

            i++;
        }

        return ans * sign;
    }
};
```

### Code Walkthrough

- **State variables:** `i` walks through `s` once, `sign` defaults to `1`, and `ans` uses `long long` so temporary overflow past 32-bit bounds cannot wrap around.
- **Leading space loop:** Only `' '` is skipped, matching the problem specification.
- **Single sign check:** Using `if` instead of `while` ensures inputs like `"+-12"` or `"--5"` stop parsing at the second sign and return `0`.
- **Digit accumulation & early clamp:** Checking `>= INT_MAX` and `<= INT_MIN` immediately prevents `long long` overflow even if `s` has 200 consecutive digits. Returning exact boundary values when `== INT_MAX` or `== INT_MIN` is also valid because further digits could only keep or push the magnitude further out of bounds.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - The index pointer `i` only moves forward from `0` to at most `n`, visiting each character at most once across all three sequential phases.
- **Space Complexity:** `O(1)`
  - Only a constant number of scalar variables (`i`, `n`, `ans`, `sign`) are allocated.

## J. Key Learnings

- **Main DSA concept:** Phase-based linear string parsing with integer overflow clamping.
- **Key observation:** Checking overflow on **every digit** inside the loop ensures `ans` stays bounded by `10 * INT_MAX + 9`, avoiding `long long` overflow on arbitrarily long digit strings.
- **Common mistakes:**
  - Using `while` instead of `if` for sign characters (`"+-12"` should return `0`, not `-12`).
  - Skipping whitespace *after* reading a sign (`"- 5"` should return `0`, not `-5`).
  - Waiting until after the loop to clamp overflow (breaks 64-bit `long long` for 20+ digit inputs).
  - Forgetting to pass `static_cast<unsigned char>` to `isdigit()` in general C++ code.
- **When to reuse this pattern:** Custom lexical parsers, calculator tokenizers, config-value converters, and problems requiring safe arithmetic clamping.
- **Similar problems:**
  - [Reverse Integer](https://leetcode.com/problems/reverse-integer/) (Medium)
  - [Valid Number](https://leetcode.com/problems/valid-number/) (Hard)
  - [Check if Numbers Are Ascending in a Sentence](https://leetcode.com/problems/check-if-numbers-are-ascending-in-a-sentence/) (Easy)
