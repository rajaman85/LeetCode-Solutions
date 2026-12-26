# 312. Burst Balloons

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 312 |
| **Title** | Burst Balloons |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, Dynamic Programming (Interval DP / Reverse Thinking) |
| **LeetCode URL** | [https://leetcode.com/problems/burst-balloons/](https://leetcode.com/problems/burst-balloons/) |
| **C++ Solution** | [0312-burst-balloons.cpp](./0312-burst-balloons.cpp) |

## B. Understand the Problem

- **What is given?** An integer array `nums` of length `n` representing balloons, each painted with a non-negative integer.
- **What do we need to find?** The maximum total coins you can earn by bursting all balloons in an optimal order.
- **Constraints & rules:**
  - Bursting balloon `i` awards `nums[i - 1] * nums[i] * nums[i + 1]` coins (using the *currently remaining* adjacent balloons).
  - Out-of-bounds neighbors act like balloons with value `1`.
  - `n == nums.length`, `1 <= n <= 300`, `0 <= nums[i] <= 100`.
- **Expected output:** A single integer — the maximum coins collectable.

## C. Examples

### Example 1

```text
Input: nums = [3,1,5,8]
Output: 167
Explanation:
nums = [3,1,5,8] --> [3,5,8] --> [3,8] --> [8] --> []
coins =  3*1*5    +   3*5*8   +  1*3*8  + 1*8*1 = 167
```

### Example 2

```text
Input: nums = [1,5]
Output: 10
```

**Why Example 2 gives 10:** Bursting `1` first gives `1 * 1 * 5 = 5`, then bursting `5` gives `1 * 5 * 1 = 5`, total `10`. (Bursting `5` first gives `1 * 5 * 1 + 1 * 1 * 1 = 6`.)

## D. Brute Force Approach

Try every possible permutation of bursting order via backtracking. Removing a balloon changes the adjacency of remaining balloons, so we must pass the shrunk array to recursive calls.

- **Time Complexity:** `O(n!)` — there are `n!` bursting orders.
- **Space Complexity:** `O(n^2)` (or `O(n)` with linked-list simulation).
- **Why optimize?** For `n = 300`, `300!` is unimaginably huge. Even memoizing the set of remaining balloons takes `O(2^n)` states — far too slow.

## E. Optimized Approach

### Main Observation (Think Backwards: Pick the *Last* Balloon!)

If you choose which balloon to burst **first**, the left and right halves suddenly become adjacent and **depend on each other**.

Flip the question around: **which balloon `k` in interval `[left, right]` should burst LAST?**

When `k` is the last balloon standing inside `[left, right]`:
- All balloons in `[left, k - 1]` have already been burst (using `nums[left - 1]` and `nums[k]` as their fixed outer boundaries!).
- All balloons in `[k + 1, right]` have already been burst (using `nums[k]` and `nums[right + 1]` as their fixed outer boundaries!).
- The left and right subproblems are **completely independent**!
- When `k` finally bursts, its surviving neighbors are guaranteed to be `nums[left - 1]` and `nums[right + 1]`, awarding:

```text
nums[left - 1] * nums[k] * nums[right + 1]
```

### Sentinel Padding & DP State

Pad `nums` with a `1` at the front and a `1` at the back, so real balloons sit at indices `1 .. n` and boundary lookups `nums[left - 1]` / `nums[right + 1]` never go out of bounds.

Define `dp[left][right]` as the maximum coins obtainable by bursting **all** balloons strictly inside the closed interval `[left, right]`:

```text
dp[left][right] = max over k in [left..right] of (
    nums[left - 1] * nums[k] * nums[right + 1]
    + dp[left][k - 1]
    + dp[k + 1][right]
)
```

Compute intervals bottom-up by increasing length `len = 1 .. n` so both smaller intervals `dp[left][k - 1]` and `dp[k + 1][right]` are already filled.

### Beginner Intuition

Choosing what happens *last* freezes the walls around the subproblem. Because `k` stays alive until the end, it acts like a divider wall between the left side and the right side, breaking a messy interdependent problem into clean, independent pieces.

## F. Step-by-Step Dry Run

Trace on **Example 1**: `nums = [3, 1, 5, 8]` → padded: `[1, 3, 1, 5, 8, 1]` (`n = 4`).

### `len = 1` (single balloon intervals)
- `dp[1][1]` (`[3]`): `1 * 3 * 1 = 3`
- `dp[2][2]` (`[1]`): `3 * 1 * 5 = 15`
- `dp[3][3]` (`[5]`): `1 * 5 * 8 = 40`
- `dp[4][4]` (`[8]`): `5 * 8 * 1 = 40`

### `len = 2`
- `dp[1][2]` (`[3, 1]`, walls `1, 5`):
  - `k=1` (3 last): `1*3*5 + 0 + dp[2][2] = 15 + 15 = 30`
  - `k=2` (1 last): `1*1*5 + dp[1][1] + 0 = 5 + 3 = 8` → **`30`**
- `dp[2][3]` (`[1, 5]`, walls `3, 8`):
  - `k=2` (1 last): `3*1*8 + 0 + dp[3][3] = 24 + 40 = 64`
  - `k=3` (5 last): `3*5*8 + dp[2][2] + 0 = 120 + 15 = 135` → **`135`**
- `dp[3][4]` (`[5, 8]`, walls `1, 1`):
  - `k=3` (5 last): `1*5*1 + 0 + dp[4][4] = 5 + 40 = 45`
  - `k=4` (8 last): `1*8*1 + dp[3][3] + 0 = 8 + 40 = 48` → **`48`**

### `len = 3`
- `dp[1][3]` (`[3, 1, 5]`, walls `1, 8`):
  - `k=1`: `1*3*8 + 0 + dp[2][3] = 24 + 135 = 159`
  - `k=2`: `1*1*8 + dp[1][1] + dp[3][3] = 8 + 3 + 40 = 51`
  - `k=3`: `1*5*8 + dp[1][2] + 0 = 40 + 30 = 70` → **`159`**
- `dp[2][4]` (`[1, 5, 8]`, walls `3, 1`):
  - `k=2`: `3*1*1 + 0 + dp[3][4] = 3 + 48 = 51`
  - `k=3`: `3*5*1 + dp[2][2] + dp[4][4] = 15 + 15 + 40 = 70`
  - `k=4`: `3*8*1 + dp[2][3] + 0 = 24 + 135 = 159` → **`159`**

### `len = 4`
- `dp[1][4]` (`[3, 1, 5, 8]`, walls `1, 1`):
  - `k=1`: `1*3*1 + 0 + dp[2][4] = 3 + 159 = 162`
  - `k=2`: `1*1*1 + dp[1][1] + dp[3][4] = 1 + 3 + 48 = 52`
  - `k=3`: `1*5*1 + dp[1][2] + dp[4][4] = 5 + 30 + 40 = 75`
  - `k=4`: `1*8*1 + dp[1][3] + 0 = 8 + 159 = 167` → **`167`**

Final answer: `dp[1][4] = 167`.

## G. Visual Explanation

```mermaid
flowchart TD
    P["Padded: [1, 3, 1, 5, 8, 1]"] --> Full["Interval [left..right], choose last balloon k"]
    Full --> Left["Left subproblem: dp[left][k - 1] (walls: left-1, k)"]
    Full --> Right["Right subproblem: dp[k + 1][right] (walls: k, right+1)"]
    Full --> Burst["Final burst of k: nums[left-1] * nums[k] * nums[right+1]"]
    Left --> Sum["Total = Left + Right + Burst"]
    Right --> Sum
    Burst --> Sum
    Sum --> Best["dp[left][right] = max over all k in [left..right]"]
```

Choosing `k` as the last balloon inside `[left..right]` keeps `k` alive as a fixed boundary separating the two independent subintervals.

## H. C++ Solution

```cpp
/*
 * Problem: 312. Burst Balloons
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Bottom-up interval DP choosing last balloon to burst
 * Time Complexity: O(n^3)
 * Space Complexity: O(n^2)
 * Link: https://leetcode.com/problems/burst-balloons/
 */

class Solution {
public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        nums.insert(nums.begin(), 1);
        nums.push_back(1);

        vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));

        for (int len = 1; len <= n; len++) {
            for (int left = 1; left <= n - len + 1; left++) {
                int right = left + len - 1;

                for (int k = left; k <= right; k++) {
                    int coins = nums[left - 1] * nums[k] * nums[right + 1]
                              + dp[left][k - 1]
                              + dp[k + 1][right];

                    dp[left][right] = max(dp[left][right], coins);
                }
            }
        }

        return dp[1][n];
    }
};
```

### Code Breakdown

- `nums.insert(nums.begin(), 1); nums.push_back(1);` adds sentinel `1`s at both ends so every interval always has valid outer neighbors. *(Minor caveat: this mutates the caller's `nums` vector in-place; building a separate padded copy avoids that side effect.)*
- `dp` is sized `(n + 2) x (n + 2)` and zero-initialized so empty intervals like `dp[left][left - 1]` or `dp[right + 1][right]` naturally contribute `0`.
- The outer loop grows `len` from `1` to `n`, ensuring smaller subintervals are solved before larger ones need them.
- The inner loop tries every `k` as the last balloon in `[left, right]` and keeps the maximum coin total.
- `return dp[1][n];` returns the answer covering all original balloons.

## I. Complexity Analysis

- **Time Complexity:** `O(n^3)` — three nested loops: `len` (`1..n`), `left` (`1..n-len+1`), and `k` (`left..right`). With `n <= 300`, roughly `n^3 / 6 ≈ 4.5 × 10^6` iterations run comfortably fast in C++.
- **Space Complexity:** `O(n^2)` — the 2D `dp` table of size `(n + 2) × (n + 2)`.

## J. Key Learnings

- **Main DSA Concept:** Interval DP (Matrix Chain Multiplication family) with reverse-order thinking.
- **Key Observation:** Picking the *first* action couples subproblems; picking the *last* action decouples them because the chosen element remains as a fixed boundary.
- **Common Mistakes:**
  - Multiplying `nums[k - 1] * nums[k] * nums[k + 1]` instead of `nums[left - 1] * nums[k] * nums[right + 1]`. (When `k` bursts last, the balloons between `left-1..k-1` and `k+1..right+1` are already gone!)
  - Iterating `left` from `1..n` and `right` from `left..n` without going by increasing length — that reads uncomputed cells.
  - Mutating the input vector `nums` unexpectedly when padding with sentinels (prefer a local copy in production code).
- **When to Reuse This Pattern:** Problems involving merging/removing elements in a range where cost depends on adjacent survivors (e.g., Matrix Chain Multiplication, Minimum Cost to Merge Stones, Minimum Score Triangulation of Polygon).
- **Similar Problems:**
  - [Minimum Cost to Merge Stones](https://leetcode.com/problems/minimum-cost-to-merge-stones/) (Hard)
