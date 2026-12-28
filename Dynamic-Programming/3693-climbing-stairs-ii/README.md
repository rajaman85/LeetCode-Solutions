# 3693. Climbing Stairs II

## A. Problem Overview

- **Problem:** 3693. Climbing Stairs II
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Dynamic Programming
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/climbing-stairs-ii/](https://leetcode.com/problems/climbing-stairs-ii/)
- **Solution File:** [3693-climbing-stairs-ii.cpp](./3693-climbing-stairs-ii.cpp)

## B. Understand the Problem

You start at step `0` (cost `0`) and want to reach step `n`.

From any step `i`, you can jump forward by `1`, `2`, or `3` steps to step `j`. The cost of that jump is:

`costs[j] + (j - i)^2`

*(Note: in the problem statement `costs` is 1-indexed, so in C++ step `i` has cost `costs[i - 1]`.)*

Return the minimum total cost to reach step `n`.

## C. Examples

- **Example 1:** `n = 4, costs = [1,2,3,4]` → **`13`**
  - Optimal path `0 → 1 → 2 → 4`: `(1 + 1^2) + (2 + 1^2) + (4 + 2^2) = 2 + 3 + 8 = 13`.
- **Example 2:** `n = 4, costs = [5,1,6,2]` → **`11`**
  - Optimal path `0 → 2 → 4`: `(1 + 2^2) + (2 + 2^2) = 5 + 6 = 11`.
- **Example 3:** `n = 3, costs = [9,8,3]` → **`12`**
  - Jump straight `0 → 3`: `3 + 3^2 = 12`.

## D. Brute Force Approach

Try every sequence of jump sizes `{1, 2, 3}` recursively until reaching `n`.

- **Time Complexity:** `O(3^n)` — hopelessly slow for `n <= 10^5`.
- **Space Complexity:** `O(n)` call stack.

## E. Optimized Approach

This has clean **optimal substructure**: the best way to reach step `i` must come from step `i - 1`, `i - 2`, or `i - 3`.

- Define `dp[i]` = minimum cost to reach step `i`, initialized to `INT_MAX` with `dp[0] = 0`.
- For each step `i` from `1` to `n`:
  - Try each jump length `j` in `{1, 2, 3}` where `i - j >= 0`:
  - `dp[i] = min(dp[i], dp[i - j] + costs[i - 1] + j * j)`.
- Return `dp[n]`.

## F. Step-by-Step Dry Run

`n = 4, costs = [5, 1, 6, 2]`:

| Step `i` | `costs[i - 1]` | `j = 1` (`+1`) | `j = 2` (`+4`) | `j = 3` (`+9`) | `dp[i]` |
| :---: | :---: | :---: | :---: | :---: | :---: |
| 0 | — | — | — | — | `0` |
| 1 | 5 | `0 + 5 + 1 = 6` | — | — | `6` |
| 2 | 1 | `6 + 1 + 1 = 8` | `0 + 1 + 4 = 5` | — | `5` |
| 3 | 6 | `5 + 6 + 1 = 12` | `6 + 6 + 4 = 16` | `0 + 6 + 9 = 15` | `12` |
| 4 | 2 | `12 + 2 + 1 = 15` | `5 + 2 + 4 = 11` | `6 + 2 + 9 = 17` | **`11`** |

## G. Visual Explanation

```mermaid
flowchart LR
    S0["dp[0] = 0"] -- "+1^2 + 5" --> S1["dp[1] = 6"]
    S0 -- "+2^2 + 1" --> S2["dp[2] = 5"]
    S2 -- "+2^2 + 2" --> S4["dp[4] = 11"]
    S1 -- "+1^2 + 1" --> S2
    S2 -- "+1^2 + 6" --> S3["dp[3] = 12"]
    S3 -- "+1^2 + 2" --> S4
```

## H. C++ Solution

```cpp
class Solution {
public:
    int climbStairs(int n, vector<int>& costs) {
        vector<int> dp(n + 1, INT_MAX);
        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= 3; j++) {
                if (i - j >= 0) {
                    int cost = dp[i - j] + costs[i - 1] + j * j;
                    dp[i] = min(dp[i], cost);
                }
            }
        }

        return dp[n];
    }
};
```

- `costs[i - 1]` maps the 1-indexed step `i` to C++'s 0-indexed vector.
- Max possible answer is roughly `n * (10^4 + 1) ≈ 10^9`, which fits safely inside a signed 32-bit `int`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — outer loop runs `n` times and inner loop runs at most `3` times.
- **Space Complexity:** `O(n)` — for the `dp` array of size `n + 1` (can optionally be optimized to `O(1)` by keeping only the last 3 values).

## J. Key Learnings

- **Main Concept:** Classic 1D pull-DP transition with a fixed small jump window.
- **Common Mistake:** Using `costs[i]` instead of `costs[i - 1]` (off-by-one error), or forgetting `dp[0] = 0`.
- **When to Reuse:** Min Cost Climbing Stairs, Frog Jump, House Robber, and any linear sequence optimization with bounded lookback.
