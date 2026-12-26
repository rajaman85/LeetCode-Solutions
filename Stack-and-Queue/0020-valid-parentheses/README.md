# 20. Valid Parentheses

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 20 |
| **Title** | Valid Parentheses |
| **Difficulty** | Easy |
| **Topics & Patterns** | String, Stack, Bracket Sequences |
| **LeetCode URL** | [https://leetcode.com/problems/valid-parentheses/](https://leetcode.com/problems/valid-parentheses/) |
| **C++ Solution** | [0020-valid-parentheses.cpp](./0020-valid-parentheses.cpp) |
| **Interactive Visualization** | [visualization.html](./visualization.html) |

## B. Understand the Problem

- **What is given?** A string `s` consisting solely of six bracket characters: `'('`, `')'`, `'{'`, `'}'`, `'['`, and `']'`.
- **What do we need to find?** Whether `s` is a *valid* bracket sequence (`true` or `false`).
- **Conditions for validity:**
  1. Every opening bracket must be closed by a bracket of the **same type**.
  2. Opening brackets must be closed in the **correct order** (most recently opened must be closed first — no interleaving like `"([)]"`).
  3. Every closing bracket must have a matching opening bracket before it (and no unmatched opening brackets may remain at the end).
- **Expected output:** A boolean (`true` if valid, `false` otherwise).

### Constraints

- 1 <= s.length <= 10^(4)
- s consists of parentheses only '()[]{}'.

## C. Examples

**Example 1:**

- **Input:** `s = "()"`
- **Output:** `true`
- **Explanation:** The single `'('` is immediately closed by the matching `')'`, leaving no unclosed brackets.

**Example 2:**

- **Input:** `s = "()[]{}"`
- **Output:** `true`
- **Explanation:** Each pair of matching brackets opens and closes completely before the next pair begins.

**Example 3:**

- **Input:** `s = "(]"`
- **Output:** `false`
- **Explanation:** The opening `'('` is followed by `']'`, which is the wrong bracket type.

**Example 4:**

- **Input:** `s = "([])"`
- **Output:** `true`
- **Explanation:** `'['` opens inside `'('`, closes first with `']'`, and then `'('` closes with `')'`.

**Example 5:**

- **Input:** `s = "([)]"`
- **Output:** `false`
- **Explanation:** `'['` was opened most recently, so `']'` must appear before `')'`. Instead `')'` appears first, violating nesting order.

## D. Brute Force Approach

A naive approach repeatedly scans the string looking for adjacent matching pairs (`"()"`, `"[]"`, or `"{}"`) and removes them until no more pairs can be removed:

1. While `s` still contains `"()"`, `"[]"`, or `"{}"`, erase one occurrence from `s`.
2. When no removable pair remains, return `true` if `s` is empty, otherwise `false`.

- **Time Complexity:** `O(n^2)` — each removal can take `O(n)` to scan and shift characters, and there can be up to `n / 2` removals.
- **Space Complexity:** `O(n)` — if modifying a copy of the string (or `O(1)` extra space if mutating in place, though still slow).
- **Why optimize?** With `s.length <= 10^4`, an `O(n^2)` loop can perform tens of millions of character shifts in the worst case (deeply nested brackets like `"((((...))))"`). We can check validity in a single pass.

## E. Optimized Approach

- **Main observation:** Brackets follow **Last-In, First-Out (LIFO)** ordering. Whenever you see a closing bracket, the bracket it *must* match is always the **most recently opened, still-unclosed** bracket.
- **Data structure:** A `stack<char>` storing opening brackets waiting to be closed.
- **Why it works:**
  - When we read an opening bracket (`'('`, `'['`, `'{'`), we push it onto the stack because it is now the newest unmatched opener.
  - When we read a closing bracket (`')'`, `']'`, `'}'`):
    - If the stack is empty, there is no opener left to match it, so return `false`.
    - Otherwise, pop the top opener and verify its type matches the current closing bracket. If not, return `false`.
  - After scanning the entire string, the string is valid **if and only if** the stack is empty (meaning no unmatched openers remain).
- **How to arrive at it / Beginner intuition:** Think of nested brackets like Russian dolls or stacked trays. You always have to close the innermost (topmost) open doll before you can close the one around it. That exact "last opened, first closed" behavior is the textbook definition of a stack.
- **Minor optional tweak:** Odd-length strings can never be valid, so returning `false` early when `s.size() % 2 == 1` skips work on those cases without changing asymptotic complexity. The submitted solution keeps the logic clean and direct without that branch.

## F. Step-by-Step Dry Run

### Trace 1: `s = "([])"` (Valid — Example 4)

| Step | Index `i` | `ch` | Action | Stack (bottom -> top) | Result |
| --- | --- | --- | --- | --- | --- |
| 1 | 0 | `'('` | Opening bracket -> push `'('` | `['(']` | continue |
| 2 | 1 | `'['` | Opening bracket -> push `'['` | `['(', '[']` | continue |
| 3 | 2 | `']'` | Closing bracket -> top is `'['`, pop; matches `']'` | `['(']` | continue |
| 4 | 3 | `')'` | Closing bracket -> top is `'('`, pop; matches `')'` | `[]` | continue |
| End | - | - | Check `st.empty()` -> `true` | `[]` | **`true`** |

### Trace 2: `s = "([)]"` (Invalid — Example 5)

| Step | Index `i` | `ch` | Action | Stack (bottom -> top) | Result |
| --- | --- | --- | --- | --- | --- |
| 1 | 0 | `'('` | Opening bracket -> push `'('` | `['(']` | continue |
| 2 | 1 | `'['` | Opening bracket -> push `'['` | `['(', '[']` | continue |
| 3 | 2 | `')'` | Closing bracket -> top is `'['`, pop; `')'` does not match `'['` | `['(']` | **`false`** |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: empty stack st"] --> B["Read next char ch in s"]
    B --> C{"ch is '(', '[' or '{'?"}
    C -->|Yes| D["Push ch onto st"]
    D --> H{"More chars?"}
    C -->|No| E{"st is empty?"}
    E -->|Yes| F["Return false"]
    E -->|No| G["top = st.top(); st.pop()"]
    G --> I{"top matches ch?"}
    I -->|No| F
    I -->|Yes| H
    H -->|Yes| B
    H -->|No| J{"st is empty?"}
    J -->|Yes| K["Return true"]
    J -->|No| F
```

Each character enters the loop once: opening brackets wait on the stack, closing brackets pop and verify against the most recent opener, and only an empty stack at the end yields `true`.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 20. Valid Parentheses
 * Difficulty: Easy
 * Primary Topic: Stack and Queue
 * Approach: Match opening and closing brackets using a stack
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/valid-parentheses/
 */

#include <stack>
#include <string>
using namespace std;

class Solution {
public:
    bool isValid(string s) {
        stack<char> st;
        for (char ch : s) {
            if (ch == '(' || ch == '[' || ch == '{') {
                st.push(ch);
            } else {
                if (st.empty()) {
                    return false;
                }
                char top = st.top();
                st.pop();
                if (ch == ')' && top != '(') return false;
                if (ch == ']' && top != '[') return false;
                if (ch == '}' && top != '{') return false;
            }
        }
        return st.empty();
    }
};
```

### Code Walkthrough

- `stack<char> st;` stores opening brackets that have not yet found a matching closer.
- The `if (ch == '(' || ch == '[' || ch == '{')` branch pushes every opening bracket onto `st`.
- Inside the `else` branch, `if (st.empty()) return false;` guards against calling `st.top()` / `st.pop()` on an empty stack when a stray closing bracket appears.
- The three `if` checks confirm that `top` is the exact opening counterpart of `ch`; any mismatch immediately exits with `false`.
- `return st.empty();` catches leftover unclosed opening brackets such as `"((("`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — where `n = s.length()`. Each character is visited once, pushed at most once, and popped at most once. All stack operations (`push`, `top`, `pop`, `empty`) take `O(1)` time.
- **Space Complexity:** `O(n)` — in the worst case (for example, `s = "((((((("`), all `n` characters are opening brackets and reside on `st` simultaneously.

## J. Key Learnings

- **Main DSA concept:** Stack (LIFO matching).
- **Key observation:** In valid nested expressions, a closing symbol always pairs with the latest unmatched opening symbol.
- **Common mistakes:**
  - Calling `st.top()` before checking `st.empty()` (crash on inputs like `")"`).
  - Returning `true` after the loop instead of `st.empty()` (wrong answer on inputs like `"("`).
  - Only counting open vs. close brackets per type (fails on interleaved strings like `"([)]"`).
- **When to reuse this pattern:** Anytime you validate nested delimiters, HTML/XML tags, function call blocks, or evaluate expressions with matching pairs.
- **Similar problems:**
  - [Generate Parentheses](https://leetcode.com/problems/generate-parentheses/) (Medium)
  - [Longest Valid Parentheses](https://leetcode.com/problems/longest-valid-parentheses/) (Hard)
  - [Remove Invalid Parentheses](https://leetcode.com/problems/remove-invalid-parentheses/) (Hard)
  - [Check If Word Is Valid After Substitutions](https://leetcode.com/problems/check-if-word-is-valid-after-substitutions/) (Medium)
