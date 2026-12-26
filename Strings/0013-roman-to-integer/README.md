# 13. Roman to Integer

## A. Problem Overview

- **Problem Number:** 13
- **Title:** Roman to Integer
- **Difficulty:** Easy
- **Topics & Patterns:** Hash Table, Math, String
- **LeetCode Link:** [Roman to Integer](https://leetcode.com/problems/roman-to-integer/)
- **C++ Solution:** [0013-roman-to-integer.cpp](./0013-roman-to-integer.cpp)

## B. Understand the Problem

- **What is given?** A valid Roman numeral string `s` of length `1` to `15`, representing an integer in `[1, 3999]`, composed only of `'I'`, `'V'`, `'X'`, `'L'`, `'C'`, `'D'`, `'M'`.
- **Symbol values:**
  - `I = 1`, `V = 5`, `X = 10`, `L = 50`, `C = 100`, `D = 500`, `M = 1000`.
- **What do we need to find?** The integer value represented by `s`.
- **Key rule:** Roman numerals are usually ordered largest to smallest left-to-right and added together. In six special subtractive pairs (`IV`, `IX`, `XL`, `XC`, `CD`, `CM`), a **smaller** symbol appears immediately before a **larger** symbol, meaning that smaller value is **subtracted** instead of added.
- **Expected output:** Return the resulting integer value.

## C. Examples

### Example 1

```text
Input: s = "III"
Output: 3
Explanation: III = 3.
```

### Example 2

```text
Input: s = "LVIII"
Output: 58
Explanation: L = 50, V= 5, III = 3.
```

### Example 3

```text
Input: s = "MCMXCIV"
Output: 1994
Explanation: M = 1000, CM = 900, XC = 90 and IV = 4.
```

### Constraints

- `1 <= s.length <= 15`
- `s` contains only the characters `('I', 'V', 'X', 'L', 'C', 'D', 'M')`.
- It is guaranteed that `s` is a valid roman numeral in the range `[1, 3999]`.

## D. Brute Force Approach

A more verbose approach explicitly checks for every one of the 6 two-character subtractive substrings (`"IV"`, `"IX"`, `"XL"`, `"XC"`, `"CD"`, `"CM"`) using `if/else` chains, advancing `i += 2` on a match and `i += 1` otherwise. It still runs in `O(n)` time and `O(1)` space, so it isn't asymptotically worse — it is simply more error-prone and harder to maintain than using the single universal rule below.

## E. Optimized Approach

- **Main observation:** You do not need to hardcode all 6 subtractive pairs! In every valid Roman numeral, a symbol `s[i]` is subtracted **if and only if** its value is strictly smaller than the symbol immediately to its right (`mp[s[i]] < mp[s[i + 1]]`). Otherwise, it is added.
- **Data structures used:** An `unordered_map<char, int>` storing the 7 Roman symbol values.
- **Why it works:**
  - For `IV`: `'I' (1) < 'V' (5)` so we do `-1`, then `'V' (5)` has no larger neighbor so we do `+5`. Total: `-1 + 5 = 4`.
  - For `CM`: `'C' (100) < 'M' (1000)` gives `-100 + 1000 = 900`.
  - Because `s` is guaranteed valid, no non-subtractive pair ever puts a smaller symbol before a larger one.
- **Beginner intuition:** Just look one step ahead. "Am I smaller than my right neighbor? Subtract me. Otherwise, add me."
- **Constant-factor note:** Replacing `unordered_map<char, int>` with a small `switch` helper function (or fixed 128-element array) avoids heap allocation and hashing overhead while keeping the exact same `O(n)` time and `O(1)` space.

## F. Step-by-Step Dry Run

Trace on **Example 3:** `s = "MCMXCIV"` (`size = 7`). Initially: `ans = 0`.

| `i` | `s[i]` (`val`) | `s[i+1]` (`nextVal`) | `val < nextVal`? | Operation | `ans` |
| --- | --- | --- | --- | --- | --- |
| 0 | `'M'` (1000) | `'C'` (100) | No | `+1000` | 1000 |
| 1 | `'C'` (100) | `'M'` (1000) | **Yes** | `-100` | 900 |
| 2 | `'M'` (1000) | `'X'` (10) | No | `+1000` | 1900 |
| 3 | `'X'` (10) | `'C'` (100) | **Yes** | `-10` | 1890 |
| 4 | `'C'` (100) | `'I'` (1) | No | `+100` | 1990 |
| 5 | `'I'` (1) | `'V'` (5) | **Yes** | `-1` | 1989 |
| 6 | `'V'` (5) | none (end) | No | `+5` | **1994** |

Final returned value: **`1994`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Build map mp for I, V, X, L, C, D, M"] --> B["ans = 0, i = 0"]
    B --> C{"i < s.size()?"}
    C -- "No" --> D["Return ans"]
    C -- "Yes" --> E{"i + 1 < s.size() and mp[s[i]] < mp[s[i+1]]?"}
    E -- "Yes" --> F["ans -= mp[s[i]]"]
    E -- "No" --> G["ans += mp[s[i]]"]
    F --> H["i++"]
    G --> H
    H --> C
```

Each iteration inspects only the current symbol and its immediate right neighbor, deciding between subtraction and addition in constant time.

## H. C++ Solution

```cpp
/*
 * Problem: 13. Roman to Integer
 * Difficulty: Easy
 * Primary Topic: Strings
 * Approach: Map Roman symbols and subtract when smaller than next symbol
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/roman-to-integer/
 */

class Solution {
public:
    int romanToInt(string s) {
        unordered_map<char, int> mp = {
            {'I', 1},
            {'V', 5},
            {'X', 10},
            {'L', 50},
            {'C', 100},
            {'D', 500},
            {'M', 1000}
        };

        int ans = 0;

        for (int i = 0; i < s.size(); i++) {
            if (i + 1 < s.size() && mp[s[i]] < mp[s[i + 1]]) {
                ans -= mp[s[i]];
            } else {
                ans += mp[s[i]];
            }
        }

        return ans;
    }
};
```

### Code Walkthrough

- **Lookup table `mp`:** Stores the exact integer value for all 7 Roman symbols.
- **Bounds check `i + 1 < s.size()`:** Prevents reading past the end of `s` when evaluating the final character (which is always added).
- **Unified subtraction rule:** `mp[s[i]] < mp[s[i + 1]]` handles all six subtractive cases (`IV`, `IX`, `XL`, `XC`, `CD`, `CM`) without special-case branches or skipping indices.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - The single loop iterates over all `n` characters of `s`, performing `O(1)` average-time hash-map lookups per character.
- **Space Complexity:** `O(1)`
  - The map always contains exactly 7 fixed entries regardless of input length.

## J. Key Learnings

- **Main DSA concept:** One-step lookahead rule with a constant-size lookup table.
- **Key observation:** In a valid Roman numeral, comparing `value(s[i])` against `value(s[i + 1])` replaces all six special subtraction cases with one clean condition.
- **Common mistakes:**
  - Accessing `s[i + 1]` without checking `i + 1 < s.size()`.
  - Subtracting `s[i]` *and* skipping `i + 1` (forgetting to add `s[i + 1]`).
  - Writing `<=` instead of `<`, which would subtract equal adjacent symbols like `"II"` or `"XX"`.
- **When to reuse this pattern:** Rule-based decoding where a symbol's sign or effect depends on its immediate neighbor.
- **Similar problems:**
  - [Integer to Roman](https://leetcode.com/problems/integer-to-roman/) (Medium)
