# 70. Climbing Stairs

## A. Problem Overview

- **Problem Number:** 70
- **Title:** Climbing Stairs
- **Difficulty:** Easy
- **Topics & Patterns:** Math, Dynamic Programming, Memoization
- **LeetCode URL:** https://leetcode.com/problems/climbing-stairs/
- **Solution Code:** [0070-climbing-stairs.cpp](./0070-climbing-stairs.cpp)

---

## B. Understand the Problem

- **What is given?** An integer `n` representing the total number of steps in a staircase.
- **What do we need to find?** The number of **distinct ways** to climb from step `0` to step `n`.
- **Conditions / Rules:**
  - Each move lets you climb either **1 step** or **2 steps**.
  - Order matters (`1 + 2` and `2 + 1` count as two distinct ways).
  - `1 <= n <= 45`.
- **Expected output:** An integer representing the total number of distinct sequences of 1s and 2s that sum to `n`.

---

## C. Examples

### Example 1

```
Input: n = 2
Output: 2
Explanation: There are two ways to climb to the top.
1. 1 step + 1 step
2. 2 steps
```

### Example 2

```
Input: n = 3
Output: 3
Explanation: There are three ways to climb to the top.
1. 1 step + 1 step + 1 step
2. 1 step + 2 steps
3. 2 steps + 1 step
```

### Constraints

- `1 <= n <= 45`

---

## D. Brute Force Approach

Use plain recursion: to reach step `n`, count `climb(n - 1) + climb(n - 2)`, returning `n` when `n <= 2`.

- **Time Complexity:** `O(2^n)` — the recursion tree branches into two calls at every node, recomputing the same smaller values exponentially many times.
- **Space Complexity:** `O(n)` for the maximum recursion depth.
- **Why optimization is needed:** For `n = 45`, plain recursion makes over a billion function calls and causes Time Limit Exceeded (TLE).

---

## E. Optimized Approach

- **Core Observation:** To arrive at step `n`, your **last move** was either:
  - a 1-step jump from step `n - 1`, or
  - a 2-step jump from step `n - 2`.
  So `ways(n) = ways(n - 1) + ways(n - 2)` — the classic Fibonacci recurrence!
- **Base Cases:**
  - `n = 1` → `1` way (`1`)
  - `n = 2` → `2` ways (`1+1`, `2`)
  Combined cleanly as `if (n <= 2) return n;`.
- **Data Structure:** A memoization array `vector<int> dp(n + 1, -1)` initialized to `-1` (meaning "not yet computed").
- **Why Memoization Works:** Before recursing, `solve(n, dp)` checks `if (dp[n] != -1) return dp[n];`. Each subproblem `3..n` is calculated **exactly once** and cached for instant `O(1)` lookup on future visits.
- **Beginner Intuition:** Think of solving a math worksheet where you write each answer down in a notebook. Whenever the same question pops up again, you read it from the notebook instead of redoing the work.
- **Further Space Optimization Note:** The submitted code uses top-down memoization (`O(n)` time, `O(n)` space including the call stack). A bottom-up iterative version with just two variables (`prev1`, `prev2`) computes the same result in `O(n)` time and `O(1)` space.

---

## F. Step-by-Step Dry Run

Because Examples 1 (`n = 2`) and 2 (`n = 3`) are tiny (`n = 2` exits immediately at the base case), let's trace **`n = 4`** to see memoization and overlapping subproblems in action:

- `climbStairs(4)` creates `dp = [-1, -1, -1, -1, -1]` and calls `solve(4, dp)`.

| Call # | Function Call | Cache Check `dp[k]` | Action | Returned | `dp` Array State |
| --- | --- | --- | --- | --- | --- |
| 1 | `solve(4)` | `dp[4] == -1` (miss) | Calls `solve(3) + solve(2)` | pending | `[-1, -1, -1, -1, -1]` |
| 2 | `solve(3)` | `dp[3] == -1` (miss) | Calls `solve(2) + solve(1)` | pending | `[-1, -1, -1, -1, -1]` |
| 3 | `solve(2)` | base case | Returns `2` directly | `2` | `[-1, -1, -1, -1, -1]` |
| 4 | `solve(1)` | base case | Returns `1` directly | `1` | `[-1, -1, -1, -1, -1]` |
| 5 | `solve(3)` resumes | — | Stores `dp[3] = 2 + 1 = 3` | `3` | `[-1, -1, -1, 3, -1]` |
| 6 | `solve(2)` | base case | Returns `2` directly | `2` | `[-1, -1, -1, 3, -1]` |
| 7 | `solve(4)` resumes | — | Stores `dp[4] = 3 + 2 = 5` | `5` | `[-1, -1, -1, 3, 5]` |

**Final Output:** `5` (the 5 ways are `1+1+1+1`, `1+1+2`, `1+2+1`, `2+1+1`, `2+2`).
*(For `n = 5`, `solve(5)` computes `solve(4) + solve(3)`, and `solve(3)` is a **cache hit** returning `dp[3] = 3` immediately without recursing!)*

---

## G. Visual Explanation

```mermaid
flowchart TD
    S4["solve(4)"] --> S3["solve(3) -> caches dp[3] = 3"]
    S4 --> S2a["solve(2) -> base case 2"]
    S3 --> S2b["solve(2) -> base case 2"]
    S3 --> S1["solve(1) -> base case 1"]
    S3 -.->|"Reused via dp[3] if called by solve(5)"| S5["solve(5)"]
```

*Walkthrough:* `solve(4)` breaks down into `solve(3)` and `solve(2)`. Once `dp[3]` is saved, any larger call such as `solve(5)` reads `dp[3]` in `O(1)` instead of expanding the entire subtree again.

---

## H. C++ Solution

```cpp
/*
 * Problem: 70. Climbing Stairs
 * Difficulty: Easy
 * Primary Topic: Dynamic Programming
 * Approach: Top-down recursion with memoization vector
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/climbing-stairs/
 */

class Solution {
public:
    int solve(int n,vector<int> &dp){
        //base case
        if(n<=2)
          return n;

        if(dp[n]!=-1)
          return dp[n];

        dp[n]=solve(n-1,dp)+solve(n-2,dp);
        return dp[n];
    }
    int climbStairs(int n) {
        if(n<=2)
         return n;
        vector<int> dp(n+1,-1);
        return solve(n,dp);
    }
};
```

### Line-by-Line Explanation

- `if (n <= 2) return n;` — Base cases: 1 way for `n = 1` and 2 ways for `n = 2` (checked in both `climbStairs` to avoid allocating `dp` unnecessarily, and inside `solve` to stop recursion).
- `vector<int> dp(n + 1, -1);` — Allocates the memo table indexed `0..n`, using `-1` as the "unvisited" sentinel.
- `int solve(int n, vector<int> &dp)` — Passes `dp` **by reference** (`&`) so every recursive call reads and updates the same shared table (passing by value would break memoization!).
- `if (dp[n] != -1) return dp[n];` — Returns the cached answer if this step count has already been solved.
- `dp[n] = solve(n - 1, dp) + solve(n - 2, dp);` — Computes the recurrence, caches it in `dp[n]`, and returns it.

---

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — Each state from `3` to `n` is computed at most once; subsequent lookups hit `dp[n]` in `O(1)`.
- **Space Complexity:** `O(n)` — Both the memoization vector `dp` (size `n + 1`) and the recursion call stack (depth at most `n`) take linear space. *(Bottom-up with two variables reduces space to `O(1)`.)*

---

## J. Key Learnings

- **Main DSA Concept:** Top-Down Dynamic Programming (Recursion + Memoization) and Fibonacci-style recurrence.
- **Key Observation:** Counting ways to reach `n` depends only on the last step taken (`1` or `2`), cleanly decomposing the problem into `f(n - 1) + f(n - 2)`.
- **Common Mistakes:**
  - Passing the memo vector by value instead of by reference (`vector<int>& dp`), turning `O(n)` back into `O(2^n)`.
  - Forgetting `dp` size should be `n + 1` so index `n` is valid.
  - Note on overflow: for `n = 45`, `f(45) = 1,836,311,903`, which fits just inside a 32-bit signed `int` (`2,147,483,647`). For larger `n`, use `long long`.
- **When to Reuse This Pattern:** Anytime a problem asks "how many ways" to reach a state using fixed step sizes, tiling problems, or decoding strings.
- **Similar Problems:**
  - [Min Cost Climbing Stairs](https://leetcode.com/problems/min-cost-climbing-stairs/) (Easy)
  - [Fibonacci Number](https://leetcode.com/problems/fibonacci-number/) (Easy)
  - [N-th Tribonacci Number](https://leetcode.com/problems/n-th-tribonacci-number/) (Easy)
  - [Minimum Rounds to Complete All Tasks](https://leetcode.com/problems/minimum-rounds-to-complete-all-tasks/) (Medium)
