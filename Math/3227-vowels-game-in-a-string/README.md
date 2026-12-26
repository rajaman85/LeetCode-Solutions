# 3227. Vowels Game in a String

## A. Problem Overview

- **Problem #:** 3227
- **Title:** Vowels Game in a String
- **Difficulty:** Medium
- **Topics & Patterns:** Math, String, Brainteaser, Game Theory
- **LeetCode URL:** [https://leetcode.com/problems/vowels-game-in-a-string/](https://leetcode.com/problems/vowels-game-in-a-string/)
- **C++ Solution:** [3227-vowels-game-in-a-string.cpp](./3227-vowels-game-in-a-string.cpp)

## B. Understand the Problem

- **What is given?** A lowercase English string `s`.
- **What to find?** Whether Alice wins if both Alice and Bob play optimally.
- **Conditions:**
  - Alice goes first and must delete any non-empty substring with an **odd** number of vowels (`a, e, i, o, u`).
  - Bob goes second and must delete any non-empty substring with an **even** number of vowels (note: `0` is even!).
  - The first player with no valid move loses.
- **Expected output?** `true` if Alice wins, `false` otherwise.

## C. Examples

### Example 1

```text
Input: s = "leetcoder"
Output: true
Explanation:
Alice can win the game as follows:
- Alice plays first, she can delete the underlined substring in s = "leetcoder" which contains 3 vowels. The resulting string is s = "der".
- Bob plays second, he can delete the underlined substring in s = "der" which contains 0 vowels. The resulting string is s = "er".
- Alice plays third, she can delete the whole string s = "er" which contains 1 vowel.
- Bob plays fourth, since the string is empty, there is no valid play for Bob. So Alice wins the game.
```

Because `"leetcoder"` has at least one vowel (`4` vowels total: `e, e, o, e`), Alice can always force a win.

### Example 2

```text
Input: s = "bbcd"
Output: false
Explanation:
There is no valid play for Alice in her first turn, so Alice loses the game.
```

`"bbcd"` contains `0` vowels, so no substring has an odd number of vowels. Alice has no legal move on turn 1.

### Constraints

- `1 <= s.length <= 10^(5)`
- `s` consists only of lowercase English letters.

## D. Brute Force Approach

Trying to simulate all possible substring deletions with minimax/DP fails completely because `s.length` can be `10^5`, giving `O(n^2)` substrings per state and exponentially many game states. Instead, analyzing the total vowel count `V` immediately collapses the entire game tree into a single condition.

## E. Optimized Approach

- **Main observation (Case Analysis on Vowel Count `V`):**
  1. **`V == 0` (no vowels):** Every substring has `0` (even) vowels. Alice has zero valid moves on her very first turn, so **Bob wins (`false`)**.
  2. **`V` is odd (`1, 3, 5, ...`):** On turn 1, Alice deletes the **entire string `s`**. The string is now empty, so Bob has no move and **Alice wins (`true`)**.
  3. **`V` is even and positive (`2, 4, 6, ...`):** On turn 1, Alice deletes a substring containing `V - 1` vowels (which is odd!), leaving a non-empty string containing **exactly `1` vowel** (Wait: what if she deletes a prefix ending at the `(V-1)`-th vowel? That leaves the last vowel intact!).
     - Now Bob must delete a substring with an *even* number of vowels. Since only `1` vowel remains, Bob can only delete `0` vowels (consonants).
     - Therefore, after Bob's turn, **that `1` vowel is still in the string** (possibly with fewer consonants around it).
     - On Alice's next turn, Alice deletes the entire remaining string (which has `1` vowel — odd!). Now the string is empty, Bob cannot move, and **Alice wins (`true`)**.
- **Data structures:** None — just a single linear scan looking for any vowel.
- **Why it works:** All three cases prove: **Alice wins if and only if `s` contains at least one vowel.**
- **Beginner intuition:** You never need to count *all* vowels or figure out *which* substring to cut. Just finding a single vowel guarantees Alice wins.

## F. Step-by-Step Dry Run

### Trace 1 — Example 1: `s = "leetcoder"`

| Index | Character `c` | Is Vowel? | Action |
| --- | --- | --- | --- |
| `0` | `'l'` | No | continue |
| `1` | `'e'` | **Yes** | immediately return **`true`** |

### Trace 2 — Example 2: `s = "bbcd"`

| Index | Character `c` | Is Vowel? | Action |
| --- | --- | --- | --- |
| `0` | `'b'` | No | continue |
| `1` | `'b'` | No | continue |
| `2` | `'c'` | No | continue |
| `3` | `'d'` | No | end of loop -> return **`false`** |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Total vowels V in s"] --> B{"V == 0?"}
    B -- Yes --> C["Alice has no valid move -> return false"]
    B -- No --> D{"V is odd?"}
    D -- Yes --> E["Alice removes entire string -> return true"]
    D -- No --> F["V >= 2 and even: Alice leaves 1 vowel"]
    F --> G["Bob can only remove 0 vowels -> 1 vowel stays"]
    G --> H["Alice removes remaining string -> return true"]
```

Notice that both non-zero branches (`V` odd and `V >= 2` even) end in `true`, so the entire code reduces to checking whether any vowel exists.

## H. C++ Solution

```cpp
/*
 * Problem: 3227. Vowels Game in a String
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Game theory check: Alice wins iff s contains at least one vowel
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/vowels-game-in-a-string/
 */

class Solution {
public:
    bool doesAliceWin(string s) {
        for(char c :s){
            if(c=='a'||c=='e'||c=='i'||c=='o'||c=='u') return true;
        }
        return false;
    }
};
```

- `for (char c : s)` — scans the string from left to right.
- `if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') return true;` — exits early as soon as a single vowel is found (`V >= 1`).
- `return false;` — reached only when `s` contains zero vowels (`V == 0`).

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — in the worst case (no vowels, or only the last character is a vowel), checks all `n` characters once; often exits even earlier on the first vowel.
- **Space Complexity:** `O(1)` — only uses a loop character variable `c`.

## J. Key Learnings

- **Main DSA concept:** Game theory reduction & parity invariants.
- **Key observation:** Players can only remove odd/even counts of vowels; since `0` is even, Bob can never get rid of the last vowel.
- **Common mistakes:**
  - Overthinking the substring removal rules and forgetting that Alice can delete the *entire* string in one turn when `V` is odd.
  - Forgetting that `0` vowels is an **even** count (so Bob can delete consonant-only substrings).
  - Unnecessarily counting *all* vowels when early-returning on the first vowel is sufficient.
- **When to reuse this pattern:** "Alice and Bob take turns removing substrings/elements with odd vs. even property" — test small counts (`0, 1, 2, 3, 4`) first to spot forced wins.
- **Similar problems:** Stone Game (LeetCode 877), Divisor Game (LeetCode 1025), Nim Game (LeetCode 292).
