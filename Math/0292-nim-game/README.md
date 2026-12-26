# 292. Nim Game

## A. Problem Overview

- **Problem Number:** 292
- **Title:** Nim Game
- **Difficulty:** Easy
- **Topics & Patterns:** Math, Brainteaser, Minimax, Game Theory, Nim Game, Impartial Game
- **LeetCode URL:** [https://leetcode.com/problems/nim-game/](https://leetcode.com/problems/nim-game/)
- **C++ Solution:** [./0292-nim-game.cpp](./0292-nim-game.cpp)

## B. Understand the Problem

- **What is given?** An integer `n` representing the initial number of stones in a heap (`1 <= n <= 2^31 - 1`).
- **What do we need to find?** Whether **you** (the first player) can guarantee a win assuming both players play optimally.
- **Game rules:**
  - Players alternate turns; you go first.
  - On each turn, remove **1, 2, or 3** stones.
  - The player who removes the **last stone** wins.
- **Expected output:** `true` if you have a winning strategy, `false` otherwise.

## C. Examples

**Example 1:**

- **Input:** `n = 4`
- **Output:** `false`
- **Explanation:** These are the possible outcomes:
  1. You remove 1 stone. Your friend removes 3 stones, including the last stone. Your friend wins.
  2. You remove 2 stones. Your friend removes 2 stones, including the last stone. Your friend wins.
  3. You remove 3 stones. Your friend removes the last stone. Your friend wins.
  In all outcomes, your friend wins.

**Example 2:**

- **Input:** `n = 1`
- **Output:** `true`
- **Explanation:** You take the single stone and win immediately.

**Example 3:**

- **Input:** `n = 2`
- **Output:** `true`
- **Explanation:** You take both stones and win immediately.

**Constraints:**

- `1 <= n <= 2^(31) - 1`

## D. Brute Force Approach

Use Dynamic Programming / Minimax recursion: `win[i]` is `true` if any of `win[i - 1]`, `win[i - 2]`, or `win[i - 3]` is `false` (meaning you can leave your opponent in a losing state).

- **Time Complexity:** `O(n)` — impossible for `n = 2^31 - 1` (~2.14 billion).
- **Space Complexity:** `O(n)` (or `O(1)` keeping the last 3 values).
- **Why optimize?** Printing out the first 12 values of `win[i]` immediately exposes a repeating cycle of length 4, collapsing `O(n)` to `O(1)`.

## E. Optimized Approach

The submitted solution checks the **losing-state invariant `n % 4 == 0`**.

- **Main observation (backward induction):**
  - `n = 1, 2, 3`: **Win** — take all remaining stones.
  - `n = 4`: **Lose** — no matter if you take `1, 2,` or `3`, you leave `3, 2,` or `1` stones (all winning positions for your friend).
  - `n = 5, 6, 7`: **Win** — take `1, 2,` or `3` stones to force your friend onto `4`!
  - `n = 8`: **Lose** — taking `1, 2,` or `3` leaves `7, 6,` or `5`, and your friend simply responds with `3, 2,` or `1` (completing a group of `4`) to push you right back onto `4`!
- **General theorem:** A player facing a multiple of `4` always loses against optimal play (the opponent mirrors every move `x` with `4 - x`). A player facing any non-multiple of `4` always wins by removing `n % 4` stones on turn 1, handing a multiple of `4` to the opponent and mirroring every move thereafter.

## F. Step-by-Step Dry Run

Table of winning/losing states for `n = 1..10`:

| `n` | `n % 4` | Result (`canWinNim(n)`) | Optimal First Move |
|----:|--------:|-------------------------|--------------------|
| 1 | 1 | `true` | Take 1 -> leaves 0 (instant win) |
| 2 | 2 | `true` | Take 2 -> leaves 0 (instant win) |
| 3 | 3 | `true` | Take 3 -> leaves 0 (instant win) |
| 4 | 0 | `false` | Any move leaves 1, 2, or 3 (opponent wins) |
| 5 | 1 | `true` | Take 1 -> leaves 4 (losing state for friend) |
| 6 | 2 | `true` | Take 2 -> leaves 4 (losing state for friend) |
| 7 | 3 | `true` | Take 3 -> leaves 4 (losing state for friend) |
| 8 | 0 | `false` | Friend replies with `4 - move` -> leaves 4 |
| 9 | 1 | `true` | Take 1 -> leaves 8 (losing state for friend) |
| 10 | 2 | `true` | Take 2 -> leaves 8 (losing state for friend) |

Matches all three official examples (`4 -> false`, `1 -> true`, `2 -> true`).

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: int n"] --> B{"n % 4 == 0?"}
    B -- "Yes" --> C["Return false (opponent mirrors moves with 4 - x)"]
    B -- "No" --> D["Return true (take n % 4 stones to force multiple of 4)"]
```

A single modulo check captures the entire impartial-game strategy across `2^31 - 1` possible inputs.

## H. C++ Solution

```cpp
/*
 * Problem: 292. Nim Game
 * Difficulty: Easy
 * Primary Topic: Math
 * Approach: Game theory winning condition n % 4 != 0
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/nim-game/
 */

class Solution {
public:
    bool canWinNim(int n) {
        if(n%4==0){
            return false;
        }
        else{
            return true;
        }
    }
};
```

**Code Walkthrough:**

- Checks whether `n` is divisible by `4`. If yes, returns `false`; otherwise returns `true`.
- Note: Can equivalently be written as the one-liner `return n % 4 != 0;`.

## I. Complexity Analysis

- **Time Complexity:** `O(1)` — a single modulo operation.
- **Space Complexity:** `O(1)` — no extra memory used.

## J. Key Learnings

- **Main DSA Concept:** **Impartial Game Theory** (winning vs. losing positions, modulo periodicity).
- **Key Observation:** When players may take `1..k` items and the last move wins, the losing states are exactly the multiples of `k + 1`. Here `k = 3`, so losing states are multiples of `4`.
- **Common Mistakes:**
  - Trying to solve `n <= 2^31 - 1` with DP/recursion (TLE / MLE).
  - Flipping the condition and returning `n % 4 == 0`.
- **When to Reuse This Pattern:** Subtraction games ("take 1..k stones", "divisor game", "stone game") — compute small cases `n = 1..15` first to spot the invariant or periodicity!
- **Similar Problems:**
  - [Flip Game II](https://leetcode.com/problems/flip-game-ii/) (Medium)
