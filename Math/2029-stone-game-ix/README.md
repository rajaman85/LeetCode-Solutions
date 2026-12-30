# 2029. Stone Game IX

## A. Problem Overview

- **Problem:** 2029. Stone Game IX
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Math, Greedy, Counting, Game Theory
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/stone-game-ix/](https://leetcode.com/problems/stone-game-ix/)
- **Solution File:** [2029-stone-game-ix.cpp](./2029-stone-game-ix.cpp)

## B. Understand the Problem

Alice and Bob take turns removing stones from `stones` (Alice moves first). Whoever makes the running sum of removed stones divisible by `3` **loses**. If all stones run out with no sum divisible by `3`, **Bob wins**.

Return `true` if Alice wins under optimal play, otherwise `false`.

## C. Examples

- **Example 1:** `stones = [2,1]` → **`true`** (Alice picks either, Bob must take the other making sum `3`).
- **Example 2:** `stones = [2]` → **`false`** (Alice takes `2`, no stones left, Bob wins).
- **Example 3:** `stones = [5,1,2,4,3]` → **`false`**.

## D. Brute Force Approach

Memoized minimax over `(cnt0, cnt1, cnt2, mod3, turn)`.

- **Time Complexity:** `O(n^3)` states.
- **Space Complexity:** `O(n^3)`.

## E. Optimized Approach

Only `x % 3` matters! Count `cnt[0]`, `cnt[1]`, `cnt[2]`:
- After Alice starts with a `1` (or `2`), players must alternate `1 -> 1 -> 2 -> 1 -> 2 -> ...` (or `2 -> 2 -> 1 -> 2 -> 1 -> ...`) to avoid hitting `0 mod 3`.
- Each `0`-stone simply **flips turn parity** without changing the running remainder mod 3.
  - **If `cnt[0]` is even:** Alice forces Bob to hit `0 mod 3` whenever **both** `cnt[1] > 0 && cnt[2] > 0`.
  - **If `cnt[0]` is odd:** one extra skip lets Alice swap roles, so Alice wins only if the difference `abs(cnt[1] - cnt[2]) > 2` (so Bob still hits the dead-end sequence before stones run out).

## F. Step-by-Step Dry Run

- `[2, 1]`: `cnt = [0, 1, 1]`. `cnt[0]` is even → `1 > 0 && 1 > 0` → **`true`**.
- `[2]`: `cnt = [0, 0, 1]`. `cnt[0]` is even → `0 > 0` is false → **`false`**.
- `[5, 1, 2, 4, 3]`: mod 3 = `[2, 1, 2, 1, 0]` → `cnt = [1, 2, 2]`. `cnt[0]` is odd → `abs(2 - 2) = 0 > 2` is false → **`false`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Count remainders cnt[0], cnt[1], cnt[2]"] --> B{"cnt[0] % 2 == 0?"}
    B -- Yes --> C["Return cnt[1] > 0 && cnt[2] > 0"]
    B -- No --> D["Return abs(cnt[1] - cnt[2]) > 2"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    bool stoneGameIX(vector<int>& stones) {
        int cnt[3] = {};

        for (int x : stones)
            cnt[x % 3]++;

        if (cnt[0] % 2 == 0)
            return cnt[1] > 0 && cnt[2] > 0;

        return abs(cnt[1] - cnt[2]) > 2;
    }
};
```

- Counting `cnt[x % 3]` compresses the entire game state into just 3 integers.
- Notice `cnt[0]` stones act as "pass turns" because adding `0 mod 3` leaves the sum unchanged.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — single pass to count remainders mod 3.
- **Space Complexity:** `O(1)` — fixed 3-element array.

## J. Key Learnings

- **Main Concept:** Reducing game values modulo `3` reveals a closed-form parity condition.
- **Common Mistake:** Forgetting that running out of stones gives the win to **Bob** (which is why `abs(cnt[1] - cnt[2]) > 2` uses strict `>` instead of `>=`).
