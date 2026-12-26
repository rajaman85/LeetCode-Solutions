# 877. Stone Game

## A. Problem Overview

- **Problem #:** 877
- **Title:** Stone Game
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Math, Dynamic Programming, Minimax, Game Theory, Zero-Sum Game
- **LeetCode URL:** [https://leetcode.com/problems/stone-game/](https://leetcode.com/problems/stone-game/)
- **C++ Solution:** [0877-stone-game.cpp](./0877-stone-game.cpp)

## B. Understand the Problem

- **What is given?** An integer array `piles` of **even** length containing positive integers, whose **total sum is odd**.
- **What to find?** Whether Alice (the first player) wins if both Alice and Bob play optimally.
- **Conditions:**
  - Players alternate turns starting with Alice.
  - On each turn, a player takes an entire pile from either the **front** or the **back** of the remaining row.
  - No ties are possible because the total number of stones is odd.
- **Expected output?** `true` if Alice wins, `false` if Bob wins.

## C. Examples

### Example 1

```text
Input: piles = [5,3,4,5]
Output: true
Explanation:
Alice starts first, and can only take the first 5 or the last 5.
Say she takes the first 5, so that the row becomes [3, 4, 5].
If Bob takes 3, then the board is [4, 5], and Alice takes 5 to win with 10 points.
If Bob takes the last 5, then the board is [3, 4], and Alice takes 4 to win with 9 points.
This demonstrated that taking the first 5 was a winning move for Alice, so we return true.
```

In every branch where Alice opens by taking the first `5`, she finishes with more stones than Bob (`10` vs `7`, or `9` vs `8`).

### Example 2

```text
Input: piles = [3,7,2,3]
Output: true
```

The odd-indexed piles sum to `7 + 3 = 10`, while the even-indexed piles sum to `3 + 2 = 5`. Alice takes the last pile (`3`, odd index), forcing Bob to expose `7` (odd index) on his turn, and wins with at least `10` stones against `5`.

### Constraints

- `2 <= piles.length <= 500`
- `piles.length` is even.
- `1 <= piles[i] <= 500`
- `sum(piles[i])` is odd.

## D. Brute Force Approach

Use Minimax recursion on the subarray `[l, r]`:

- `solve(l, r)` = maximum net score advantage `(current player's stones - opponent's stones)` achievable on `piles[l..r]`.
- Base case: `if (l == r) return piles[l]`.
- Transition: `max(piles[l] - solve(l + 1, r), piles[r] - solve(l, r - 1))`.
- Return `solve(0, n - 1) > 0`.

- **Time Complexity:** `O(2^n)` without memoization (or `O(n^2)` with 2D DP memoization, `O(n)` space with rolling 1D DP).
- **Space Complexity:** `O(n)` recursion stack (or `O(n^2)` / `O(n)` for DP).
- **Why optimize?** Under the exact constraints of *this* problem, we can prove mathematically that Alice can **always** win — dropping both time and space to `O(1)`.

## E. Optimized Approach

- **Main observation (Parity Coloring Proof):**
  1. Color the indices **even** (`0, 2, 4, ..., n - 2`) and **odd** (`1, 3, 5, ..., n - 1`).
  2. Because `n` is **even**, the first index (`0`) is even and the last index (`n - 1`) is odd!
  3. Because the total sum is **odd**, `evenSum` and `oddSum` cannot be equal — strictly one of them is greater than the other.
  4. Suppose `evenSum > oddSum` (the symmetric argument works if `oddSum > evenSum`):
     - On turn 1, Alice takes index `0` (even).
     - The remaining row `[1, ..., n - 1]` has **odd** indices at *both* ends!
     - Whichever end Bob picks, he takes an odd index, which immediately exposes an **even** index at that same end for Alice.
     - Alice simply copies Bob's side (takes the newly exposed even index) every turn, collecting **every single even-indexed pile**!
     - Therefore Alice gets `evenSum > oddSum` and is guaranteed to win.
  5. By symmetry, if `oddSum > evenSum`, Alice starts by taking index `n - 1` (odd) and collects every odd-indexed pile.
- **Data structures:** None!
- **Why it works:** The proof guarantees the existence of a winning strategy for *every* valid input array, so `return true;` is always exact.
- **Beginner intuition:** You don't even have to take the absolute *highest* possible score — you only need to beat half the stones, and controlling the parity of the endpoints lets Alice lock onto whichever half (all evens or all odds) is strictly larger.
- **Caveat:** If `n` were allowed to be *odd*, or if ties were possible (`sum` even), or if we needed Alice's exact optimal score, this `O(1)` shortcut would break and you would need interval DP (`dp[l][r]`).

## F. Step-by-Step Dry Run

Demonstrating the winning parity strategy on **Example 1:** `piles = [5, 3, 4, 5]`.

| Step | Player | Remaining Piles (Indices) | Even Sum vs Odd Sum | Choice | Running Score (A : B) |
| --- | --- | --- | --- | --- | --- |
| 0 | — | `[5, 3, 4, 5]` (`0,1,2,3`) | `even = 5+4 = 9`, `odd = 3+5 = 8` | Alice chooses **even** strategy | `0 : 0` |
| 1 | Alice | `[5, 3, 4, 5]` (`0,1,2,3`) | targets even end | Takes index `0` (`5`) | `5 : 0` |
| 2 | Bob | `[3, 4, 5]` (`1,2,3`) | both ends odd (`1`, `3`) | Suppose Bob takes index `3` (`5`) | `5 : 5` |
| 3 | Alice | `[3, 4]` (`1,2`) | index `2` (even) exposed | Takes index `2` (`4`) | `9 : 5` |
| 4 | Bob | `[3]` (`1`) | forced | Takes index `1` (`3`) | `9 : 8` |

Alice finishes with `9 > 8` — winning guaranteed. (If Bob had taken index `1` in Step 2, remaining `[4, 5]` would still expose even index `2` for Alice.)

## G. Visual Explanation

```mermaid
flowchart TD
    A["n is even, total sum is odd"] --> B["Compare evenSum vs oddSum"]
    B -- "evenSum > oddSum" --> C["Alice picks index 0 (even)"]
    B -- "oddSum > evenSum" --> D["Alice picks index n - 1 (odd)"]
    C --> E["Remaining ends are both odd"]
    D --> F["Remaining ends are both even"]
    E --> G["Bob picks odd -> exposes even for Alice"]
    F --> H["Bob picks even -> exposes odd for Alice"]
    G --> I["Alice always gets the strictly larger sum -> true"]
    H --> I
```

The diagram captures the parity invariant: once Alice picks the winning color on turn 1, Bob is permanently trapped with two ends of the *losing* color.

## H. C++ Solution

```cpp
/*
 * Problem: 877. Stone Game
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Game theory observation: first player always wins with even piles
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/stone-game/
 */

class Solution {
public:
    bool stoneGame(vector<int>& piles) {
        return true;
    }
};
```

- `return true;` — directly encodes the parity theorem proved above: under even length and odd total sum, Alice always has a forced win regardless of the values inside `piles`.

## I. Complexity Analysis

- **Time Complexity:** `O(1)` — returns immediately without reading any elements of `piles`.
- **Space Complexity:** `O(1)` — allocates no extra memory.

## J. Key Learnings

- **Main DSA concept:** Zero-sum game theory & invariant proofs (with interval DP as the general technique).
- **Key observation:** In interviews, *always* state and prove the parity invariant before writing `return true;`, and be prepared to write the `O(n^2)` interval DP solution (since interviewers often ask the follow-up: "What if `n` can be odd or the sum can be even?").
- **Common mistakes:**
  - Submitting `return true;` blindly without understanding *why* both constraints (`piles.length` even AND `sum` odd) are essential.
  - Using a greedy strategy ("always pick the larger endpoint"), which actually loses on cases like `[3, 7, 2, 3]` if you don't check parity/DP!
- **When to reuse this pattern:** Two-player turn-based games on arrays where constraints force parity invariants; fall back to minimax DP (`dp[l][r]`) whenever the invariant does not hold.
- **Similar problems:** [Stone Game V](https://leetcode.com/problems/stone-game-v/) (Hard), [Stone Game VI](https://leetcode.com/problems/stone-game-vi/) (Medium), [Stone Game VII](https://leetcode.com/problems/stone-game-vii/) (Medium), [Stone Game VIII](https://leetcode.com/problems/stone-game-viii/) (Hard).
