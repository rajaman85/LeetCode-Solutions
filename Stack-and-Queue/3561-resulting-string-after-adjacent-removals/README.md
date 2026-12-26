# 3561. Resulting String After Adjacent Removals

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 3561 |
| **Title** | Resulting String After Adjacent Removals |
| **Difficulty** | Medium |
| **Topics & Patterns** | String, Stack, Simulation |
| **LeetCode URL** | [https://leetcode.com/problems/resulting-string-after-adjacent-removals/](https://leetcode.com/problems/resulting-string-after-adjacent-removals/) |
| **C++ Solution** | [3561-resulting-string-after-adjacent-removals.cpp](./3561-resulting-string-after-adjacent-removals.cpp) |

## B. Understand the Problem

- **What is given?** A string `s` of lowercase English letters (`'a'`–`'z'`).
- **What do we need to do?** Repeatedly remove the **leftmost pair of adjacent characters** that are consecutive in the alphabet — in either order (like `"ab"` or `"ba"`), with the alphabet treated as **circular** (so `'a'` and `'z'` are also consecutive!).
- **Conditions:**
  - After removing a pair, the remaining characters shift left to close the gap — potentially creating a *new* adjacent removable pair (cascading removals).
  - Stop when no two adjacent characters are circularly consecutive.
- **Expected output:** The final string after all possible removals.

### Constraints

- 1 <= s.length <= 10^(5)
- s consists only of lowercase English letters.

## C. Examples

**Example 1:**

- **Input:** `s = "abc"`
- **Output:** `"c"`
- **Explanation:** Remove `"ab"`, leaving `"c"`. No further operations are possible.

**Example 2:**

- **Input:** `s = "adcb"`
- **Output:** `""`
- **Explanation:** Remove `"dc"`, leaving `"ab"`. Removing `"dc"` brings `'a'` and `'b'` together, so remove `"ab"`, leaving `""`.

**Example 3:**

- **Input:** `s = "zadb"`
- **Output:** `"db"`
- **Explanation:** `'z'` and `'a'` are circularly consecutive, so remove `"za"`, leaving `"db"`. `'d'` and `'b'` differ by `2`, so stop.

## D. Brute Force Approach

Repeatedly scan `s` from left to right to find the first index `i` where `s[i]` and `s[i + 1]` are circularly consecutive, erase both characters with `s.erase(i, 2)`, and restart from the beginning until a full scan finds no removable pair.

- **Time Complexity:** `O(n^2)` — each removal scans and shifts up to `n` characters, and up to `n / 2` removals can occur (e.g., nested pairs like `"adcb..."`).
- **Space Complexity:** `O(1)` auxiliary.
- **Why optimize?** With `s.length <= 10^5`, `O(n^2)` reaches `10^{10}` operations and times out. A stack maintains the already-reduced prefix so every cascading check happens in `O(1)`!

## E. Optimized Approach

- **Main observation:** Maintain the **already-reduced prefix** of `s` in a stack `ans`. Because `ans` contains *zero* removable adjacent pairs, appending the next character `c` can create **at most one** removable pair — specifically between `ans.back()` and `c` — and that pair is automatically the **leftmost** removable pair in the entire string!
- **Circular adjacency formula:**
  Two lowercase letters `x` and `y` (`'a'..'z'`, ASCII `97..122`) are circularly consecutive if and only if:
  `abs(x - y) == 1 || abs(x - y) == 25`
  - `abs(x - y) == 1` covers normal neighbors (`'a'/'b'`, `'b'/'a'`, ..., `'y'/'z'`).
  - `abs(x - y) == 25` covers the circular wrap-around pair (`'a'/'z'` and `'z'/'a'`, since `'z' - 'a' = 25`).
- **Data structure:** A `std::string ans` used directly as a stack (`push_back` / `pop_back`).
- **Why it works:**
  - If `ans` is non-empty and `ans.back()` is circularly consecutive with `c`, pop `ans.back()` (canceling both characters). That automatically exposes the character before `ans.back()` so the *next* input character can cascade against it!
  - Otherwise, push `c` onto `ans`.
  - No inner `while` loop is needed because `ans` never contained an internal removable pair before `c` arrived.
- **Beginner intuition:** Think of it like matching parentheses or removing adjacent duplicates — except here two characters "cancel out" if they sit next to each other on a circular alphabet clock (`a-b-c-...-z-a`).

## F. Step-by-Step Dry Run

### Trace 1: `s = "adcb"` (Cascading Removal — Example 2)

| Index | Char `c` | `ans.back()` | `abs(back - c)` | Consecutive? | Action | `ans` after |
| --- | --- | --- | --- | --- | --- | --- |
| 0 | `'a'` | (empty) | - | - | Push `'a'` | `"a"` |
| 1 | `'d'` | `'a'` | `\|97-100\| = 3` | No | Push `'d'` | `"ad"` |
| 2 | `'c'` | `'d'` | `\|100-99\| = 1` | Yes | Pop `'d'` | `"a"` |
| 3 | `'b'` | `'a'` | `\|97-98\| = 1` | Yes | Pop `'a'` | `""` |

Output: **`""`**.

### Trace 2: `s = "zadb"` (Circular Wrap-Around — Example 3)

| Index | Char `c` | `ans.back()` | `abs(back - c)` | Consecutive? | Action | `ans` after |
| --- | --- | --- | --- | --- | --- | --- |
| 0 | `'z'` | (empty) | - | - | Push `'z'` | `"z"` |
| 1 | `'a'` | `'z'` | `\|122-97\| = 25` | Yes | Pop `'z'` | `""` |
| 2 | `'d'` | (empty) | - | - | Push `'d'` | `"d"` |
| 3 | `'b'` | `'d'` | `\|100-98\| = 2` | No | Push `'b'` | `"db"` |

Output: **`"db"`**.

## G. Visual Explanation

```mermaid
flowchart LR
    A["Empty string stack ans"] --> B["Read next char c in s"]
    B --> C{"ans not empty?"}
    C -->|No| F["ans.push_back(c)"]
    C -->|Yes| D{"abs(ans.back() - c) is 1 or 25?"}
    D -->|Yes| E["ans.pop_back()"]
    D -->|No| F
    E --> G{"More chars?"}
    F --> G
    G -->|Yes| B
    G -->|No| H["Return ans"]
```

Every iteration preserves the invariant that `ans` contains no adjacent circularly consecutive characters, so a single check against `ans.back()` accurately simulates repeated leftmost-pair deletion.

## H. C++ Solution

```cpp
/*
 * Problem: 3561. Resulting String After Adjacent Removals
 * Difficulty: Medium
 * Primary Topic: Stack and Queue
 * Approach: Use string as a stack popping circularly adjacent pairs
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/resulting-string-after-adjacent-removals/
 */

class Solution {
public:
    string resultingString(string s) {
        string ans;

        for (char c : s) {
            if (!ans.empty() &&
                (abs(ans.back() - c) == 1 || abs(ans.back() - c) == 25)) {
                ans.pop_back();
            }
            else {
                ans.push_back(c);
            }
        }

        return ans;
    }
};
```

### Code Walkthrough

- `string ans;` serves both as the stack and as the final return value (no extra copy or reverse).
- `abs(ans.back() - c) == 1 || abs(ans.back() - c) == 25` handles both standard adjacency (`a`/`b`, `b`/`a`, ...) and wrap-around adjacency (`a`/`z`, `z`/`a`). Because `char` operands undergo integer promotion before subtraction, `ans.back() - c` is computed as a signed `int` without unsigned underflow.
- Note that `ans.back()` and `c` are removed together simply by calling `ans.pop_back()` and skipping `ans.push_back(c)`.
- Standalone compilation note: omits `#include <string>` and `<cstdlib>`/`<cmath>` (for `abs`), which LeetCode provides automatically.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — where `n = s.length()`. Each character is inspected once, pushed onto `ans` at most once, and popped at most once.
- **Space Complexity:** `O(n)` — `ans` stores up to `n` characters when no removals occur.

## J. Key Learnings

- **Main DSA concept:** Stack-based prefix reduction for cascading adjacent removals.
- **Key observation:** Keeping a reduced prefix invariant (`ans` has no removable pairs) means every new character only needs to be compared against `ans.back()`, matching exact leftmost-removal order.
- **Common mistakes:**
  - Forgetting the circular case (`abs == 25` for `'a'` and `'z'`).
  - Checking only `c - ans.back() == 1` and missing reverse pairs like `"ba"` or `"dc"`.
  - Repeatedly calling `s.erase` in a loop (`O(n^2)` TLE on `n = 10^5`).
- **When to reuse this pattern:** Any problem involving repeated cancellation of adjacent pairs (duplicates, opposite directions, valid brackets, consecutive letters).
- **Similar problems:**
  - [Remove All Adjacent Duplicates In String](https://leetcode.com/problems/remove-all-adjacent-duplicates-in-string/) (Easy)
  - [Clear Digits](https://leetcode.com/problems/clear-digits/) (Easy)
  - [Valid Parentheses](https://leetcode.com/problems/valid-parentheses/) (Easy)
