# 62. Unique Paths

## A. Problem Overview

- **Problem #:** 62
- **Title:** Unique Paths
- **Difficulty:** Medium
- **Topics & Patterns:** Math, Dynamic Programming (1D Space-Optimized Grid DP), Combinatorics
- **LeetCode URL:** [https://leetcode.com/problems/unique-paths/](https://leetcode.com/problems/unique-paths/)
- **C++ Solution:** [0062-unique-paths.cpp](./0062-unique-paths.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

---

## B. Understand the Problem

- **What is given?**
  - Dimensions `m` (rows) and `n` (columns) of a rectangular grid.
  - A robot starts at the top-left cell `(0, 0)` and wants to reach the bottom-right cell `(m - 1, n - 1)`.
- **Movement rules:**
  - At every step, the robot can only move **Down** or **Right** (never up or left).
- **What do we need to find?**
  - The total number of distinct paths from `(0, 0)` to `(m - 1, n - 1)`.
- **Expected output:**
  - A single integer (guaranteed `<= 2 * 10^9`).

---

## C. Examples

### Example 1
```text
Input: m = 3, n = 7
Output: 28
```
**Explanation:** Every valid path takes `2` Down moves and `6` Right moves (`8` moves total), giving `28` unique ways to reach `(2, 6)`.

### Example 2
```text
Input: m = 3, n = 2
Output: 3
```
**Explanation:** From the top-left corner, there are a total of `3` ways to reach the bottom-right corner:
1. Right → Down → Down
2. Down → Down → Right
3. Down → Right → Down

### Constraints
- `1 <= m, n <= 100`

---

## D. Brute Force Approach

1. Start recursion at `(0, 0)`.
2. At `(r, c)`: if at `(m - 1, n - 1)`, return `1`; if out of bounds, return `0`.
3. Otherwise return `paths(r + 1, c) + paths(r, c + 1)`.

- **Time Complexity:** `O(2^(m + n))` — blows up even around `m = n = 20`.
- **Space Complexity:** `O(m + n)` recursion depth.
- **Why optimization is needed:** Going Right then Down reaches the **exact same cell** `(r + 1, c + 1)` as going Down then Right, so pure recursion recomputes the same subgrid over and over.

---

## E. Optimized Approach

- **Main observation:** Because the robot only arrives at cell `(i, j)` from **above** `(i - 1, j)` or from the **left** `(i, j - 1)`:
  ```text
  ways(i, j) = ways(i - 1, j) + ways(i, j - 1)
  ```
- **Base cases:** Every cell in the top row (`i = 0`) and leftmost column (`j = 0`) has only **`1`** way to reach it (all Rights, or all Downs).
- **Rolling 1D space optimization:**
  - When updating left-to-right on row `i`, `dp[j]` *before* modification still holds **`ways(i - 1, j)` (from above)**, and `dp[j - 1]` *after* modification already holds **`ways(i, j - 1)` (from the left)**!
  - So the entire 2D table collapses into a single line: **`dp[j] += dp[j - 1];`**
- **Alternative textbook approach (Math / Combinatorics):**
  - Any valid path consists of exactly `m - 1` Down moves and `n - 1` Right moves in some order, so the answer is simply the binomial coefficient `C(m + n - 2, min(m - 1, n - 1))`. Computing this multiplicatively runs in **`O(min(m, n))` time and `O(1)` space**! The 1D DP approach generalizes effortlessly when obstacles or cell costs are added (e.g., Unique Paths II, Minimum Path Sum).

---

## F. Step-by-Step Dry Run

Tracing **Example 1**: `m = 3, n = 7`

Initialize row `0`: `dp = [1, 1, 1, 1, 1, 1, 1]`.

| Row `i` | `j=0` | `j=1` | `j=2` | `j=3` | `j=4` | `j=5` | `j=6` | Formula Notes |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| **Row 0** *(init)* | `1` | `1` | `1` | `1` | `1` | `1` | `1` | Only Right moves possible |
| **Row 1** (`i=1`) | `1` | `1+1=2` | `1+2=3` | `1+3=4` | `1+4=5` | `1+5=6` | `1+6=7` | `dp[j] (above) + dp[j-1] (left)` |
| **Row 2** (`i=2`) | `1` | `2+1=3` | `3+3=6` | `4+6=10` | `5+10=15` | `6+15=21` | **`7+21=28`** | Final cell `dp[6] = 28` |

Also works for `m = 1` or `n = 1`: inner loops do not execute, returning `dp[n - 1] = 1`.

---

## G. Visual Explanation

```mermaid
flowchart LR
    T["Above: old dp[j]"] --> C["New dp[j] = old dp[j] + dp[j-1]"]
    L["Left: new dp[j-1]"] --> C
```

Because `j` runs left-to-right from `1` to `n - 1`, `dp[j - 1]` already contains the current row's value (left neighbor), while `dp[j]` still holds the previous row's value (top neighbor).

[Open interactive visualization](./visualization.html)

---

## H. C++ Solution

```cpp
/*
 * Problem: 62. Unique Paths
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Space-optimized 1D bottom-up DP accumulating grid paths
 * Time Complexity: O(m * n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/unique-paths/
 */

class Solution {
public:
    int uniquePaths(int m, int n) {
        vector<int> dp(n, 1);

        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                dp[j] += dp[j - 1];
            }
        }

        return dp[n - 1];
    }
};
```

### Key Line Explanations
- `vector<int> dp(n, 1);` — Initializes row `0` (all `1`s) and guarantees column `0` (`dp[0]`) stays `1` forever since `j` starts at `1`.
- `for (int i = 1; i < m; i++)` — Simulates filling rows `1` through `m - 1` one at a time.
- `dp[j] += dp[j - 1];` — Adds the left neighbor (already updated in row `i`) to the above neighbor (still sitting in `dp[j]` from row `i - 1`).
- `return dp[n - 1];` — Bottom-right corner count.

---

## I. Complexity Analysis

- **Time Complexity:** `O(m * n)`. Nested loops run `(m - 1) * (n - 1)` constant-time additions.
- **Space Complexity:** `O(n)` for the single rolling DP array (improved from `O(m * n)` for a 2D table). *(Tip: If `n > m`, you could iterate with size `min(m, n)`.)*

---

## J. Key Learnings

- **Main DSA concept:** 2D Grid DP compressed to a 1D rolling array (Pascal's triangle on a grid!).
- **Key observation:** In-place left-to-right update preserves `dp[j]` (top) while immediately exposing updated `dp[j - 1]` (left).
- **Common mistakes:**
  - Updating `j` right-to-left (breaks the left dependency — you'd read the *previous* row's `dp[j - 1]`!).
  - Starting `j` at `0` (out-of-bounds access `dp[-1]`).
  - Forgetting that combinatorics `C(m + n - 2, m - 1)` can overflow intermediate integers unless computed carefully step by step.
- **When to reuse this pattern:** Grid path counting, minimum/maximum path sums, and any 2D DP where cell `(i, j)` only depends on `(i - 1, j)` and `(i, j - 1)`.
- **Similar problems:**
  - [Unique Paths II](https://leetcode.com/problems/unique-paths-ii/) (Medium)
  - [Minimum Path Sum](https://leetcode.com/problems/minimum-path-sum/) (Medium)
  - [Dungeon Game](https://leetcode.com/problems/dungeon-game/) (Hard)
  - [Minimum Path Cost in a Grid](https://leetcode.com/problems/minimum-path-cost-in-a-grid/) (Medium)
