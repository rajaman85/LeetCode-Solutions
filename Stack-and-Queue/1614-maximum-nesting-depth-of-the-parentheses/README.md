# 1614. Maximum Nesting Depth of the Parentheses

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 1614 |
| **Title** | Maximum Nesting Depth of the Parentheses |
| **Difficulty** | Easy |
| **Topics & Patterns** | String, Stack, Bracket Sequences |
| **LeetCode URL** | [https://leetcode.com/problems/maximum-nesting-depth-of-the-parentheses/](https://leetcode.com/problems/maximum-nesting-depth-of-the-parentheses/) |
| **C++ Solution** | [1614-maximum-nesting-depth-of-the-parentheses.cpp](./1614-maximum-nesting-depth-of-the-parentheses.cpp) |

## B. Understand the Problem

- **What is given?** A guaranteed **valid parentheses string (VPS)** `s` containing digits (`0-9`), arithmetic operators (`+`, `-`, `*`, `/`), and parentheses (`'('`, `')'`).
- **What do we need to find?** The **maximum nesting depth** of `s` — i.e., the maximum number of open, unclosed `'('` parentheses active at any point while scanning `s` from left to right.
- **Conditions:**
  - Because `s` is guaranteed valid and only uses one bracket type (`'('` and `')'`), we do not need to validate matching types or balance errors.
  - Digits and operators do not affect depth and can be ignored.
- **Expected output:** A single non-negative integer representing the deepest nesting level.

### Constraints

- 1 <= s.length <= 100
- s consists of digits 0-9 and characters '+', '-', '*', '/', '(', and ')'.
- It is guaranteed that parentheses expression s is a VPS.

## C. Examples

**Example 1:**

- **Input:** `s = "(1+(2*3)+((8)/4))+1"`
- **Output:** `3`
- **Explanation:** Digit 8 is inside of 3 nested parentheses in the string.

**Example 2:**

- **Input:** `s = "(1)+((2))+(((3)))"`
- **Output:** `3`
- **Explanation:** Digit 3 is inside of 3 nested parentheses in the string.

**Example 3:**

- **Input:** `s = "()(())((()()))"`
- **Output:** `3`
- **Explanation:** Inside the last group `"((()()))"`, reaching the innermost `'('` puts 3 open parentheses active at once.

## D. Brute Force Approach

A stack-based simulation works in `O(n)` time and `O(n)` space: push every `'('` onto a `stack<char>`, pop on every `')'`, and track `max(maxDepth, (int)st.size())`.

There is no genuinely slower brute-force needed here — the problem is already naturally single-pass `O(n)`. The real optimization is reducing **space** from `O(n)` (stack) down to **`O(1)`** (a single integer counter).

## E. Optimized Approach

- **Main observation:** When there is only **one** bracket type (`'('` and `')'`) and the string is guaranteed valid, every item pushed onto a stack would be the exact same character `'('`. So the stack's *contents* carry zero extra information — we only ever care about its **size**!
- **Data structures:** Just two integer variables:
  - `count`: the current number of open `'('` parentheses (equivalent to `st.size()`).
  - `max_num`: the highest value `count` has ever reached.
- **Why it works:**
  - Every `'('` increases the active nesting depth by `1` (`count++`); if `count` sets a new record, update `max_num = count`.
  - Every `')'` closes the innermost active pair, decreasing depth by `1` (`count--`).
  - All other characters (digits and operators) leave `count` unchanged.
- **Beginner intuition:** Imagine walking into a building where `'('` means "enter a room inside the current room" and `')'` means "step back out." You don't need to write down every room name on a stack — just keep a tally of how many doors deep you are, and remember the deepest number you saw!

## F. Step-by-Step Dry Run

Input: `s = "(1+(2*3)+((8)/4))+1"`. Initially `count = 0`, `max_num = 0`.

| Index | Char `c` | Action | `count` | `max_num` |
| --- | --- | --- | --- | --- |
| 0 | `'('` | `count++`, update `max_num` | 1 | 1 |
| 1 | `'1'` | ignore | 1 | 1 |
| 2 | `'+'` | ignore | 1 | 1 |
| 3 | `'('` | `count++`, update `max_num` | 2 | 2 |
| 4..6 | `'2'`, `'*'`, `'3'` | ignore | 2 | 2 |
| 7 | `')'` | `count--` | 1 | 2 |
| 8 | `'+'` | ignore | 1 | 2 |
| 9 | `'('` | `count++` (`2 <= max_num`) | 2 | 2 |
| 10 | `'('` | `count++`, update `max_num` | 3 | **3** |
| 11 | `'8'` | ignore | 3 | 3 |
| 12 | `')'` | `count--` | 2 | 3 |
| 13..14 | `'/'`, `'4'` | ignore | 2 | 3 |
| 15 | `')'` | `count--` | 1 | 3 |
| 16 | `')'` | `count--` | 0 | 3 |
| 17..18 | `'+'`, `'1'` | ignore | 0 | 3 |

Final returned value: **`3`**.

## G. Visual Explanation

```mermaid
flowchart LR
    A["count = 0, max_num = 0"] --> B["Read next char c in s"]
    B --> C{"c == '(' ?"}
    C -->|Yes| D["count++; max_num = max(max_num, count)"]
    C -->|No| E{"c == ')' ?"}
    E -->|Yes| F["count--"]
    E -->|No| G["Ignore c"]
    D --> H{"More chars?"}
    F --> H
    G --> H
    H -->|Yes| B
    H -->|No| I["Return max_num"]
```

A single counter tracks the current stack height without allocating any stack memory.

## H. C++ Solution

```cpp
/*
 * Problem: 1614. Maximum Nesting Depth of the Parentheses
 * Difficulty: Easy
 * Primary Topic: Stack and Queue
 * Approach: Track running parenthesis nesting depth with a counter
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/maximum-nesting-depth-of-the-parentheses/
 */

class Solution {
public:
    int maxDepth(string s) {
        int count=0;
        int max_num=0;

        for(char c : s){
            if(c=='('){
                count++;
                if(max_num<count){
                    max_num=count;
                }

            }
            else if(c==')'){
                count--;
            }

        }
        return max_num;
    }
};
```

### Code Walkthrough

- `count` mirrors the height of an implicit stack of `'('` characters.
- `if (max_num < count) max_num = count;` only needs to run right after `count++`, because `count` can only reach a new maximum when incremented.
- `else if (c == ')') count--;` closes one nesting level while all digits and operators fall through untouched.
- Standalone compilation note: omits `#include <string>` (auto-included by LeetCode).

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — where `n = s.length()`. Each character is inspected once with `O(1)` work.
- **Space Complexity:** `O(1)` — only two integer counters (`count` and `max_num`) are used.

## J. Key Learnings

- **Main DSA concept:** Stack-to-counter space optimization for single-type bracket strings.
- **Key observation:** When a stack would only hold identical symbols (all `'('`), replace the stack with an integer depth counter.
- **Common mistakes:**
  - Checking `max_num` only at the end of the loop (it will always be `0` for a valid string!).
  - Counting *total* `'('` characters instead of *simultaneously open* `'('` characters.
  - Using this counter trick on multi-type bracket problems like LeetCode 20 (fails for `([)]`).
- **When to reuse this pattern:** Single-type parenthesis depth, balance checking, or splitting nested valid parentheses strings.
- **Similar problems:**
  - [Maximum Nesting Depth of Two Valid Parentheses Strings](https://leetcode.com/problems/maximum-nesting-depth-of-two-valid-parentheses-strings/) (Medium)
