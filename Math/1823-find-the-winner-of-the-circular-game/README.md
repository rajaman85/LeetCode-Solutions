# 1823. Find the Winner of the Circular Game

## A. Problem Overview

- **Problem #:** 1823
- **Title:** Find the Winner of the Circular Game
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Math, Recursion, Queue, Simulation (Josephus Problem)
- **LeetCode URL:** [https://leetcode.com/problems/find-the-winner-of-the-circular-game/](https://leetcode.com/problems/find-the-winner-of-the-circular-game/)
- **C++ Solution:** [1823-find-the-winner-of-the-circular-game.cpp](./1823-find-the-winner-of-the-circular-game.cpp)

## B. Understand the Problem

- **What is given?** Two integers `n` (number of friends sitting in a circle, numbered `1` to `n` clockwise) and `k` (step count).
- **What to find?** The number of the last remaining friend (the winner).
- **Conditions:**
  - Start counting at friend `1`.
  - Count `k` friends clockwise (including the starting friend), wrapping around if needed.
  - Eliminate the `k`-th friend.
  - Restart counting from the friend immediately clockwise of the eliminated friend.
  - Stop when only one friend remains.
- **Expected output?** A 1-indexed integer in `[1, n]` representing the winner.

## C. Examples

### Example 1

```text
Input: n = 5, k = 2
Output: 3
Explanation: Here are the steps of the game:
1) Start at friend 1.
2) Count 2 friends clockwise, which are friends 1 and 2.
3) Friend 2 leaves the circle. Next start is friend 3.
4) Count 2 friends clockwise, which are friends 3 and 4.
5) Friend 4 leaves the circle. Next start is friend 5.
6) Count 2 friends clockwise, which are friends 5 and 1.
7) Friend 1 leaves the circle. Next start is friend 3.
8) Count 2 friends clockwise, which are friends 3 and 5.
9) Friend 5 leaves the circle. Only friend 3 is left, so they are the winner.
```

Elimination order is `2, 4, 1, 5`, leaving friend `3`.

### Example 2

```text
Input: n = 6, k = 5
Output: 1
Explanation: The friends leave in this order: 5, 4, 6, 2, 3. The winner is friend 1.
```

Counting 5 steps clockwise repeatedly eliminates `5, 4, 6, 2, 3`, so friend `1` wins.

### Constraints

- `1 <= k <= n <= 500`

### Follow up

Could you solve this problem in linear time with constant space?

## D. Brute Force Approach

Simulate the circle directly using a `vector` or `queue`:

- **Vector simulation:** Store `[1, 2, ..., n]`. Start at `idx = 0`. Repeatedly compute `idx = (idx + k - 1) % circle.size()`, erase `circle[idx]`, until `circle.size() == 1`.
  - Time: `O(n^2)` (each `erase` shifts up to `n` elements). Space: `O(n)`.
- **Queue simulation:** Push `1..n` into a queue. For each elimination, pop and push the front `k - 1` times, then pop and discard the `k`-th friend.
  - Time: `O(n * k)`. Space: `O(n)`.

- **Why optimize?** The follow-up explicitly asks for `O(n)` time and `O(1)` space — impossible with direct simulation of the circle.

## E. Optimized Approach

This is the classic **Josephus Problem**, solved bottom-up with a recurrence relation:

- **Main observation (0-indexed coordinates):**
  - Let `J(i, k)` be the 0-indexed winning position when `i` friends play with step `k`.
  - **Base case:** When `i = 1`, there is only one friend at index `0`, so `J(1, k) = 0`.
  - **Recurrence:** In a circle of size `i`, the first eliminated friend is at index `(k - 1) % i`. Counting resumes at index `k % i`. If we *re-index* the remaining `i - 1` friends so that the new start is `0`, the winner in that smaller game sits at `J(i - 1, k)`. Shifting back to the original circle of size `i` adds `k` modulo `i`:
    - `J(i, k) = (J(i - 1, k) + k) % i`
  - Convert back to 1-indexed at the end by returning `w + 1`.
- **Data structures:** Just one integer variable `w` (no arrays, no queues, no recursion stack).
- **Beginner intuition:** Think of playing the game *backwards*. With 1 friend, index `0` wins. Every time you insert the previously eliminated friend back into the circle, the circle grows to size `i` and everyone's seat index shifts forward by `k` places (wrapping around `% i`).

## F. Step-by-Step Dry Run

Trace with **Example 1:** `n = 5, k = 2`.

| `i` (Circle Size) | Previous `w` | Calculation `(w + k) % i` | New `w` (0-indexed) | Equivalent 1-indexed Seat |
| --- | --- | --- | --- | --- |
| init | — | — | `0` | `1` |
| `1` | `0` | `(0 + 2) % 1` | `0` | `1` |
| `2` | `0` | `(0 + 2) % 2` | `0` | `1` |
| `3` | `0` | `(0 + 2) % 3` | `2` | `3` |
| `4` | `2` | `(2 + 2) % 4` | `0` | `1` |
| `5` | `0` | `(0 + 2) % 5` | `2` | `3` |

Final return value: `w + 1 = 2 + 1 =` **`3`**. Matches Example 1!

*(Quick check on Example 2, `n = 6, k = 5`: `i=1 -> 0`, `i=2 -> 1`, `i=3 -> 0`, `i=4 -> 1`, `i=5 -> 1`, `i=6 -> 0`, return `0 + 1 = 1`.)*

## G. Visual Explanation

```mermaid
flowchart LR
    S1["i = 1: w = 0"] --> S2["i = 2: w = (0 + 2) % 2 = 0"]
    S2 --> S3["i = 3: w = (0 + 2) % 3 = 2"]
    S3 --> S4["i = 4: w = (2 + 2) % 4 = 0"]
    S4 --> S5["i = 5: w = (0 + 2) % 5 = 2"]
    S5 --> OUT["Return w + 1 = 3"]
```

Each arrow grows the circle by one friend and rotates the surviving winner's 0-based index by `k = 2` modulo the new circle size `i`.

## H. C++ Solution

```cpp
/*
 * Problem: 1823. Find the Winner of the Circular Game
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Iterative Josephus recurrence formula
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-the-winner-of-the-circular-game/
 */

class Solution {
public:
    int findTheWinner(int n, int k) {
        int w=0;
        for(int i=1;i<=n;i++){
            w=(w+k)%i;
        }
        return w+1;
    }

};
```

- `int w = 0;` — winner's 0-indexed position for a circle of size `1`.
- `for (int i = 1; i <= n; i++) w = (w + k) % i;` — iteratively applies the Josephus shift from size `1` up to size `n`. (Note: the `i = 1` iteration always evaluates to `0`, so starting at `i = 2` gives the same result.)
- `return w + 1;` — converts the final 0-indexed seat back to LeetCode's 1-indexed numbering.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — a single loop runs `n` times, doing one addition and one modulo per step. This satisfies the follow-up.
- **Space Complexity:** `O(1)` — only two integer variables (`w` and `i`) are allocated, avoiding the `O(n)` recursion stack of a recursive Josephus solution.

## J. Key Learnings

- **Main DSA concept:** Josephus Problem recurrence (bottom-up dynamic coordinate shifting).
- **Key observation:** Re-indexing the smaller subproblem after one elimination exposes the exact linear relation `J(i, k) = (J(i - 1, k) + k) % i`.
- **Common mistakes:**
  - Applying `% i` directly to 1-indexed positions (causes off-by-one bugs where seat `i` wraps to `0` instead of `i`). Always compute in 0-indexed space and add `1` at the end.
  - Adding `k - 1` instead of `k` in the Josephus recurrence (`k - 1` is the index *eliminated*; counting restarts at index `k`, so the shift is `+ k`).
- **When to reuse this pattern:** Circular elimination games, last-remaining-element problems, and index-mapping recurrences where deleting one element resets the origin.
- **Similar problems:** Classic Josephus Problem (e.g., `k = 2` closed form `2 * (n - 2^floor(log2 n)) + 1`), Elimination Game (LeetCode 390).
