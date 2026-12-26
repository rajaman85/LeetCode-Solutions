# 1844. Replace All Digits with Characters

## A. Problem Overview

- **Problem Number:** 1844
- **Title:** Replace All Digits with Characters
- **Difficulty:** Easy
- **Topics & Patterns:** String, ASCII Character Arithmetic, Simulation
- **LeetCode Link:** [Replace All Digits with Characters](https://leetcode.com/problems/replace-all-digits-with-characters/)
- **C++ Solution:** [1844-replace-all-digits-with-characters.cpp](./1844-replace-all-digits-with-characters.cpp)

## B. Understand the Problem

- **What is given?** A 0-indexed string `s` (`1 <= s.length <= 100`) where:
  - **Even** indices (`0, 2, 4, ...`) contain lowercase English letters.
  - **Odd** indices (`1, 3, 5, ...`) contain digit characters (`'0'`–`'9'`).
- **What operation do we apply?** Define `shift(c, x)` as the letter `x` positions after `c` in the alphabet (e.g., `shift('a', 5) = 'f'`, `shift('x', 0) = 'x'`). Replace every odd-indexed digit `s[i]` with `shift(s[i - 1], s[i] - '0')`.
- **Guaranteed condition:** `shift(s[i - 1], s[i])` never goes past `'z'`.
- **Expected output:** Return the modified string `s` after replacing all digits.

## C. Examples

### Example 1

```text
Input: s = "a1c1e1"
Output: "abcdef"
Explanation: The digits are replaced as follows:
- s[1] -> shift('a',1) = 'b'
- s[3] -> shift('c',1) = 'd'
- s[5] -> shift('e',1) = 'f'
```

### Example 2

```text
Input: s = "a1b2c3d4e"
Output: "abbdcfdhe"
Explanation: The digits are replaced as follows:
- s[1] -> shift('a',1) = 'b'
- s[3] -> shift('b',2) = 'd'
- s[5] -> shift('c',3) = 'f'
- s[7] -> shift('d',4) = 'h'
```

### Constraints

- `1 <= s.length <= 100`
- `s` consists only of lowercase English letters and digits.
- `shift(s[i-1], s[i]) <= 'z'` for all odd indices `i`.

## D. Brute Force Approach

This is a direct single-pass transformation problem — there is no distinct brute-force search to optimize. Building a separate result string and iterating over every index `i` (branching on `i % 2 == 1`) works in the same `O(n)` time, though updating odd indices directly in place is cleaner and saves memory.

## E. Optimized Approach

- **Main observation:** Only odd indices (`1, 3, 5, ...`) ever change, and each depends solely on the unchanged even-indexed letter right before it (`s[i - 1]`).
- **ASCII arithmetic trick:**
  - `s[i] - '0'` converts a digit character (e.g., `'3'`, ASCII `51`) to its integer value (`3`, since `'0'` is ASCII `48`).
  - Adding that offset to the preceding lowercase letter `s[i - 1]` gives the shifted letter directly because `'a'`–`'z'` are contiguous in ASCII (`97`–`122`).
- **Data structures used:** None — `s` (passed by value in C++) is modified directly in place.
- **Why stepping by `2` works:** Starting at `i = 1` and incrementing `i += 2` visits every odd index exactly once, skipping all even indices automatically. Even if `s` has length `1` (just a letter like `"a"`), the loop runs `0` times and returns `"a"`.

## F. Step-by-Step Dry Run

Trace on **Example 2:** `s = "a1b2c3d4e"` (`size = 9`).

| `i` | `s[i - 1]` | `s[i]` | `offset = s[i] - '0'` | `s[i - 1] + offset` | `s` After Update |
| --- | --- | --- | --- | --- | --- |
| 1 | `'a'` (97) | `'1'` | 1 | `'b'` (98) | `"abb2c3d4e"` |
| 3 | `'b'` (98) | `'2'` | 2 | `'d'` (100) | `"abbdc3d4e"` |
| 5 | `'c'` (99) | `'3'` | 3 | `'f'` (102) | `"abbdcfd4e"` |
| 7 | `'d'` (100) | `'4'` | 4 | `'h'` (104) | **`"abbdcfdhe"`** |

Next value `i = 9` fails `i < 9`. Return **`"abbdcfdhe"`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start at i = 1"] --> B{"i < s.size()?"}
    B -- "No" --> C["Return modified s"]
    B -- "Yes" --> D["offset = s[i] - '0'"]
    D --> E["s[i] = s[i - 1] + offset"]
    E --> F["i += 2"]
    F --> B
```

Every odd slot independently reads its left even neighbor and replaces itself using contiguous ASCII codes.

## H. C++ Solution

```cpp
/*
 * Problem: 1844. Replace All Digits with Characters
 * Difficulty: Easy
 * Primary Topic: Strings
 * Approach: Shift odd-indexed characters in place by previous character
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/replace-all-digits-with-characters/
 */

class Solution {
public:
    string replaceDigits(string s) {
        for (int i = 1; i < s.size(); i += 2) {
            s[i] = s[i - 1] + (s[i] - '0');
        }

        return s;
    }
};
```

### Code Walkthrough

- **`for (int i = 1; i < s.size(); i += 2)`:** Directly iterates over all odd indices, skipping even characters without an `if` branch.
- **`s[i] = s[i - 1] + (s[i] - '0');`:** Implements `shift(s[i - 1], s[i])` inline in one expression using ASCII offsets.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - The loop visits `floor(n / 2)` odd indices, performing `O(1)` work at each index.
- **Space Complexity:** `O(1)` auxiliary space
  - Modifications happen in place on the parameter string `s` with only one integer loop variable `i`.

## J. Key Learnings

- **Main DSA concept:** In-place string manipulation with ASCII arithmetic.
- **Key observation:** In ASCII, both digits `'0'..'9'` and lowercase letters `'a'..'z'` occupy contiguous blocks, so `s[i] - '0'` converts a digit char to an integer and adding it to a letter performs an alphabet shift.
- **Common mistakes:**
  - Forgetting `- '0'` and writing `s[i - 1] + s[i]` (adds `48`+ extra ASCII code!).
  - Starting the loop at `i = 0` instead of `i = 1` (reads `s[-1]` out of bounds).
  - Assuming `s.length` is always even (Example 2 has odd length `9`).
- **When to reuse this pattern:** Caesar/character-shift ciphers, alternating-index string transformations, digit-to-int character parsing.
- **Similar problems:**
  - [Shifting Letters](https://leetcode.com/problems/shifting-letters/) (Medium)
