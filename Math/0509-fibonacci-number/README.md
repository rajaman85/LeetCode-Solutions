# 509. Fibonacci Number

## A. Problem Overview

- **Problem #:** 509
- **Title:** Fibonacci Number
- **Difficulty:** Easy
- **Topics & Patterns:** Math, Dynamic Programming, Recursion, Memoization
- **LeetCode URL:** [https://leetcode.com/problems/fibonacci-number/](https://leetcode.com/problems/fibonacci-number/)
- **C++ Solution:** [0509-fibonacci-number.cpp](./0509-fibonacci-number.cpp)

## B. Understand the Problem

- **What is given?** A non-negative integer `n` (`0 <= n <= 30`).
- **What to find?** The `n`-th Fibonacci number `F(n)`.
- **Conditions:**
  - Base cases: `F(0) = 0` and `F(1) = 1`.
  - Recurrence: `F(n) = F(n - 1) + F(n - 2)` for all `n > 1`.
- **Expected output?** An integer equal to `F(n)`.

## C. Examples

### Example 1

```text
Input: n = 2
Output: 1
Explanation: F(2) = F(1) + F(0) = 1 + 0 = 1.
```

Uses the two base cases directly.

### Example 2

```text
Input: n = 3
Output: 2
Explanation: F(3) = F(2) + F(1) = 1 + 1 = 2.
```

`F(2)` evaluates to `1` and `F(1)` evaluates to `1`, summing to `2`.

### Example 3

```text
Input: n = 4
Output: 3
Explanation: F(4) = F(3) + F(2) = 2 + 1 = 3.
```

`F(3) = 2` and `F(2) = 1`, summing to `3`.

### Constraints

- `0 <= n <= 30`

## D. Brute Force Approach

The submitted C++ solution directly translates the mathematical recurrence into recursion:

1. If `n == 0`, return `0`.
2. If `n == 1`, return `1`.
3. Otherwise, recursively return `fib(n - 1) + fib(n - 2)`.

- **Time Complexity:** `O(2^n)` — each call spawns two smaller calls (more tightly `O(phi^n)` where `phi ≈ 1.618`), recomputing the same subproblems many times (e.g., `fib(2)` is computed twice for `n = 4`).
- **Space Complexity:** `O(n)` — maximum depth of the recursion call stack is `n`.
- **Why optimization is needed:** Even though `n <= 30` passes quickly on LeetCode (`~2.7 million` calls for `n = 30`), naive recursion becomes unusable around `n = 45+`.

## E. Optimized Approach

While the submitted code uses direct recursion, Fibonacci is the classic gateway to Dynamic Programming:

- **Main observation:** The recursion tree has massive *overlapping subproblems* (`F(2), F(3), ...` are evaluated repeatedly), and computing `F(i)` only depends on the previous two values `F(i - 1)` and `F(i - 2)`.
- **Memoization (Top-Down DP):** Cache each `F(k)` in an array/vector the first time it is computed. Time drops to `O(n)`, space is `O(n)`.
- **Iterative Bottom-Up DP (Space-Optimized):** Keep just two variables `prev2 = 0`, `prev1 = 1` and loop `i` from `2` to `n`:
  - `curr = prev1 + prev2`, then shift `prev2 = prev1`, `prev1 = curr`.
  - Time: **`O(n)`**, Space: **`O(1)`**.
- **Textbook fastest (Matrix Exponentiation / Fast Doubling):** Using `[[1, 1], [1, 0]]^n`, `F(n)` can be computed in **`O(log n)`** time and `O(1)` iterative space.
- **Beginner intuition:** Instead of asking the same questions over and over from the top down, write down `0, 1` and build forward one step at a time using only the last two numbers.

## F. Step-by-Step Dry Run

Tracing the **submitted recursive code** for **Example 3:** `n = 4` (depth-first left-to-right execution).

| Step | Active Call | Action | Return Value |
| --- | --- | --- | --- |
| 1 | `fib(4)` | calls `fib(3)` | pending |
| 2 | `fib(3)` | calls `fib(2)` | pending |
| 3 | `fib(2)` | calls `fib(1)` | pending |
| 4 | `fib(1)` | base case (`n == 1`) | `1` |
| 5 | `fib(2)` | calls `fib(0)` | pending |
| 6 | `fib(0)` | base case (`n == 0`) | `0` |
| 7 | `fib(2)` | `1 + 0` | `1` |
| 8 | `fib(3)` | calls `fib(1)` | pending |
| 9 | `fib(1)` | base case (`n == 1`) | `1` |
| 10 | `fib(3)` | `1 + 1` | `2` |
| 11 | `fib(4)` | calls `fib(2)` (recomputed!) | pending |
| 12 | `fib(2)` | calls `fib(1)` -> `1`, `fib(0)` -> `0` | `1` |
| 13 | `fib(4)` | `2 + 1` | **`3`** |

Notice that `fib(2)` is evaluated twice and `fib(1)` is evaluated three times — totaling **9 function calls** just for `n = 4`.

## G. Visual Explanation

```mermaid
flowchart TD
    F4["fib(4) = 3"] --> F3["fib(3) = 2"]
    F4 --> F2R["fib(2) = 1"]
    F3 --> F2L["fib(2) = 1"]
    F3 --> F1A["fib(1) = 1"]
    F2L --> F1B["fib(1) = 1"]
    F2L --> F0A["fib(0) = 0"]
    F2R --> F1C["fib(1) = 1"]
    F2R --> F0B["fib(0) = 0"]
```

The recursion tree makes the overlapping subproblems immediately visible: the entire subtree rooted at `fib(2)` appears twice, which explains why the runtime grows exponentially without memoization or iteration.

## H. C++ Solution

```cpp
/*
 * Problem: 509. Fibonacci Number
 * Difficulty: Easy
 * Primary Topic: Math
 * Approach: Direct recursion computing fib(n - 1) + fib(n - 2)
 * Time Complexity: O(2^n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/fibonacci-number/
 */

class Solution {
public:
    int fib(int n) {
        if(n==1) return 1;
        if(n==0) return 0;

        return fib(n-1)+fib(n-2);
    }
};
```

- `if (n == 1) return 1;` and `if (n == 0) return 0;` — base cases that stop the recursion and match the problem definition.
- `return fib(n - 1) + fib(n - 2);` — directly mirrors the recurrence relation, cleanly demonstrating recursion at the cost of exponential recomputation.

## I. Complexity Analysis

For the **submitted recursive solution**:

- **Time Complexity:** `O(2^n)` — each non-base call branches into two recursive calls. The total number of calls for `n` is `2 * F(n + 1) - 1`, which grows exponentially (tightly `O(phi^n)` with `phi ≈ 1.618`, commonly bounded as `O(2^n)`).
- **Space Complexity:** `O(n)` — the recursion stack reaches a maximum depth of `n` along the leftmost `fib(n) -> fib(n-1) -> ... -> fib(1)` branch.

*(For comparison, iterative bottom-up DP uses `O(n)` time and `O(1)` space.)*

## J. Key Learnings

- **Main DSA concept:** Recursion vs. overlapping subproblems (the motivation for Dynamic Programming).
- **Key observation:** When a recursive formula depends on fixed previous terms, caching or rolling variables eliminate redundant work.
- **Common mistakes:**
  - Missing one of the two base cases (`n == 0` or `n == 1`), causing infinite recursion.
  - Assuming direct recursion is `O(n)` — branching into two calls makes it exponential.
  - Forgetting that for larger `n` (above `46`), `F(n)` overflows a 32-bit signed `int`.
- **When to reuse this pattern:** Linear recurrences (`Climbing Stairs`, `Tribonacci`, `House Robber`) — start by identifying the recurrence, then optimize with memoization or rolling variables.
- **Similar problems:** [Climbing Stairs](https://leetcode.com/problems/climbing-stairs/) (Easy), [N-th Tribonacci Number](https://leetcode.com/problems/n-th-tribonacci-number/) (Easy), [Split Array into Fibonacci Sequence](https://leetcode.com/problems/split-array-into-fibonacci-sequence/) (Medium), [Length of Longest Fibonacci Subsequence](https://leetcode.com/problems/length-of-longest-fibonacci-subsequence/) (Medium).
