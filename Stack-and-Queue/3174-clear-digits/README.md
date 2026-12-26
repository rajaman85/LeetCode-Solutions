# 3174. Clear Digits

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 3174 |
| **Title** | Clear Digits |
| **Difficulty** | Easy |
| **Topics & Patterns** | String, Stack, Simulation |
| **LeetCode URL** | [https://leetcode.com/problems/clear-digits/](https://leetcode.com/problems/clear-digits/) |
| **C++ Solution** | [3174-clear-digits.cpp](./3174-clear-digits.cpp) |

## B. Understand the Problem

- **What is given?** A string `s` consisting only of lowercase English letters and digits (`'0'`–`'9'`).
- **What do we need to do?** Repeatedly remove the **first digit** along with the **closest non-digit character to its left** until no digits remain.
- **Conditions:**
  - Input is guaranteed to allow deleting every digit (so every digit will have an available letter to its left when processed).
  - Removing a pair brings characters closer together, which can expose earlier letters for subsequent digits (just like backspacing!).
- **Expected output:** The final string after all digits (and their paired letters) have been removed.

### Constraints

- 1 <= s.length <= 100
- s consists only of lowercase English letters and digits.
- The input is generated such that it is possible to delete all digits.

## C. Examples

**Example 1:**

- **Input:** `s = "abc"`
- **Output:** `"abc"`
- **Explanation:** There is no digit in the string, so nothing is deleted.

**Example 2:**

- **Input:** `s = "cb34"`
- **Output:** `""`
- **Explanation:**
  - First, remove `'3'` and the closest letter to its left (`'b'`), leaving `"c4"`.
  - Next, remove `'4'` and the closest letter to its left (`'c'`), leaving `""`.

## D. Brute Force Approach

Literally simulate the wording in a loop:
1. Scan `s` from left to right to find the first digit at index `i`.
2. Delete both `s[i]` and `s[i - 1]` using `s.erase(i - 1, 2)`.
3. Repeat until no digits remain in `s`.

- **Time Complexity:** `O(n^2)` — each `erase` shifts up to `n` characters, and there can be up to `n / 2` deletions.
- **Space Complexity:** `O(1)` auxiliary (mutating `s` in place).
- **Why optimize?** Even though `n <= 100` is small, shifting characters repeatedly is unnecessary work. A stack processes each character exactly once in `O(n)` time — and using a `string` as the stack avoids a final reverse/copy step!

## E. Optimized Approach

- **Main observation:** Each digit acts exactly like a **Backspace key** — it deletes the **most recently kept letter** to its left!
- **Data structure:** A `std::string st` used directly as a character stack (`push_back` = push, `pop_back` = pop).
- **Why it works:**
  - Iterate left-to-right through every character `c` in `s`:
    - If `c` is a letter (`!isdigit(c)`), append it with `st.push_back(c)`.
    - If `c` is a digit (`isdigit(c)`), ignore the digit and remove the closest surviving letter to its left with `st.pop_back()` (guarded by `if (!st.empty())`).
  - Because `st` already stores characters in left-to-right order, we can simply `return st;` at the end with no conversion needed.
- **Beginner intuition:** Imagine typing the letters of `s` into a text editor, except whenever you see a digit you press Backspace instead of typing it.

## F. Step-by-Step Dry Run

Input: `s = "cb34"`. Initially `st = ""`.

| Index | Char `c` | `isdigit(c)`? | Action | `st` after step |
| --- | --- | --- | --- | --- |
| 0 | `'c'` | No | `st.push_back('c')` | `"c"` |
| 1 | `'b'` | No | `st.push_back('b')` | `"cb"` |
| 2 | `'3'` | Yes | `st` non-empty -> `st.pop_back()` (removes `'b'`) | `"c"` |
| 3 | `'4'` | Yes | `st` non-empty -> `st.pop_back()` (removes `'c'`) | `""` |

Final returned string: **`""`**.

## G. Visual Explanation

```mermaid
flowchart LR
    A["Empty string stack st"] --> B["Read next char c in s"]
    B --> C{"isdigit(c)?"}
    C -->|Yes| D{"st not empty?"}
    D -->|Yes| E["st.pop_back()"]
    D -->|No| F["Do nothing"]
    C -->|No| G["st.push_back(c)"]
    E --> H{"More chars?"}
    F --> H
    G --> H
    H -->|Yes| B
    H -->|No| I["Return st"]
```

Using `std::string` as a stack models backspace deletion in one clean left-to-right pass.

## H. C++ Solution

```cpp
/*
 * Problem: 3174. Clear Digits
 * Difficulty: Easy
 * Primary Topic: Stack and Queue
 * Approach: Use string as a stack popping on each digit
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/clear-digits/
 */

class Solution {
public:
    string clearDigits(string s) {
        string st;
        for(char c: s){
            if(isdigit(c)){
                if(! st.empty()){
                    st.pop_back();
                }
            }
            else{
                st.push_back(c);
            }

        }
        return st;
    }
};
```

### Code Walkthrough

- `string st;` acts as a lightweight stack — faster and simpler than `stack<char>` because the final result is already a `string`.
- `if (!st.empty()) st.pop_back();` safely deletes the closest preceding non-digit even if called defensively on an input starting with a digit.
- C++ hygiene note: `std::isdigit(char)` is only defined for non-negative values or `EOF`. Here all inputs are ASCII lowercase letters and digits (48–57, 97–122), so it is completely safe; in general-purpose C++ code, prefer `isdigit(static_cast<unsigned char>(c))` or `c >= '0' && c <= '9'`.
- Standalone compilation note: omits `#include <string>` and `<cctype>` (auto-included by LeetCode).

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — where `n = s.length()`. Each character is visited once, pushed at most once, and popped at most once in amortized `O(1)`.
- **Space Complexity:** `O(n)` — for the output string `st` (at most `n` characters when `s` contains no digits).

## J. Key Learnings

- **Main DSA concept:** Using `std::string` as a stack to simulate cascading deletions.
- **Key observation:** "Remove a trigger symbol and the closest surviving symbol to its left" is exact LIFO stack behavior.
- **Common mistakes:**
  - Using `stack<char>` and forgetting to reverse the characters after popping them into a result string.
  - Using `s.erase` in a nested loop (`O(n^2)`) or mutating indices while iterating.
  - Forgetting to guard `pop_back()` with `!st.empty()` when generalizing beyond guaranteed inputs.
- **When to reuse this pattern:** Backspace-string comparisons, adjacent cancellation, and cascading deletion problems.
- **Similar problems:**
  - [Backspace String Compare](https://leetcode.com/problems/backspace-string-compare/) (Easy)
  - [Remove All Adjacent Duplicates In String](https://leetcode.com/problems/remove-all-adjacent-duplicates-in-string/) (Easy)
  - [Resulting String After Adjacent Removals](https://leetcode.com/problems/resulting-string-after-adjacent-removals/) (Medium)
