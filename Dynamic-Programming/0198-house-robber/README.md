# 198. House Robber

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 198 |
| **Title** | House Robber |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Dynamic Programming (1D / Rolling State DP) |
| **LeetCode URL** | [https://leetcode.com/problems/house-robber/](https://leetcode.com/problems/house-robber/) |
| **C++ Solution** | [0198-house-robber.cpp](./0198-house-robber.cpp) |
| **Interactive Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** An integer array `nums` where `nums[i]` is the amount of money hidden in house `i` along a straight street.
- **What do we need to find?** The maximum total money you can collect tonight.
- **Constraints & rules:**
  - Adjacent houses share connected alarm systems, so you **cannot** rob two houses that are right next to each other.
  - `1 <= nums.length <= 100`
  - `0 <= nums[i] <= 400`
- **Expected output:** A single non-negative integer representing the maximum money achievable without robbing adjacent houses.

## C. Examples

### Example 1

```text
Input: nums = [1,2,3,1]
Output: 4
Explanation: Rob house 1 (money = 1) and then rob house 3 (money = 3).
Total amount you can rob = 1 + 3 = 4.
```

### Example 2

```text
Input: nums = [2,7,9,3,1]
Output: 12
Explanation: Rob house 1 (money = 2), rob house 3 (money = 9) and rob house 5 (money = 1).
Total amount you can rob = 2 + 9 + 1 = 12.
```

**Why Example 2 gives 12:** Trying to rob house 2 (`7`) blocks both house 1 (`2`) and house 3 (`9`), giving at most `7 + 3 = 10` or `7 + 1 = 8`. Skipping house 2 lets you combine `2 + 9 + 1 = 12`.

## D. Brute Force Approach

For each house `i`, you face a binary choice:
1. **Skip house `i`:** Move to house `i + 1`.
2. **Rob house `i`:** Collect `nums[i]` and jump to house `i + 2` (skipping the adjacent house).

Using plain recursion, `solve(i) = max(solve(i + 1), nums[i] + solve(i + 2))`.

- **Time Complexity:** `O(2^n)` — the recursion tree branches into two calls at nearly every index and recomputes the same suffixes over and over.
- **Space Complexity:** `O(n)` — maximum recursion stack depth.
- **Why optimize?** For `n = 100`, `2^100` calls is astronomically slow. Yet there are only `n` distinct subproblems (`solve(i)` for `0 <= i < n`).

## E. Optimized Approach

### Main Observation

At any house `i`, the best loot from the first `i + 1` houses depends on only **two** choices:
1. **Skip house `i`:** You keep the best loot from houses `0..i-1` (`prev1`).
2. **Rob house `i`:** You add `nums[i]` to the best loot from houses `0..i-2` (`prev2`).

So the recurrence is simply:

```text
dp[i] = max(dp[i - 1], dp[i - 2] + nums[i])
```

### Rolling-State Optimization

Because `dp[i]` only reads the previous **two** values (`dp[i - 1]` and `dp[i - 2]`), we do not need an entire `dp` array. Two integers do all the work:
- `prev2`: best loot ending two houses back (`dp[i - 2]`)
- `prev1`: best loot ending at the previous house (`dp[i - 1]`)

Both start at `0` (representing zero money before visiting any house).

### Beginner Intuition

Think of walking down the street carrying two sticky notes: *"best total up to last house"* (`prev1`) and *"best total up to two houses ago"* (`prev2`). At each house, you only compare keeping your last note versus adding this house's cash to the note from two houses back.

## F. Step-by-Step Dry Run

Trace on **Example 2**: `nums = [2, 7, 9, 3, 1]`

| Step | Index `i` | `money` | `prev2` (before) | `prev1` (before) | Choice: `max(prev1, prev2 + money)` | `curr` | `prev2` (after) | `prev1` (after) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| Init | — | — | `0` | `0` | — | — | `0` | `0` |
| 1 | `0` | `2` | `0` | `0` | `max(0, 0 + 2)` (rob) | `2` | `0` | `2` |
| 2 | `1` | `7` | `0` | `2` | `max(2, 0 + 7)` (rob) | `7` | `2` | `7` |
| 3 | `2` | `9` | `2` | `7` | `max(7, 2 + 9)` (rob) | `11` | `7` | `11` |
| 4 | `3` | `3` | `7` | `11` | `max(11, 7 + 3)` (skip) | `11` | `11` | `11` |
| 5 | `4` | `1` | `11` | `11` | `max(11, 11 + 1)` (rob) | `12` | `11` | `12` |

Final return value: `prev1 = 12`.

## G. Visual Explanation

```mermaid
flowchart LR
    Start["Init: prev2 = 0, prev1 = 0"] --> H0["House 0 (2): curr = max(0, 0+2) = 2"]
    H0 --> H1["House 1 (7): curr = max(2, 0+7) = 7"]
    H1 --> H2["House 2 (9): curr = max(7, 2+9) = 11"]
    H2 --> H3["House 3 (3): curr = max(11, 7+3) = 11"]
    H3 --> H4["House 4 (1): curr = max(11, 11+1) = 12"]
    H4 --> Ans["Return prev1 = 12"]
```

Each node updates `curr` from the two preceding states and slides the window forward by setting `prev2 = prev1` and `prev1 = curr`.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 198. House Robber
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Constant-space rolling DP tracking previous two states
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/house-robber/
 */

class Solution {
public:
    int rob(vector<int>& nums) {
        int prev2 = 0, prev1 = 0;

        for (int money : nums) {
            int curr = max(prev1, prev2 + money);
            prev2 = prev1;
            prev1 = curr;
        }

        return prev1;
    }
};
```

### Code Breakdown

- `int prev2 = 0, prev1 = 0;` initializes the base cases before house `0` (empty prefix yields `0`).
- `int curr = max(prev1, prev2 + money);` evaluates skipping the current house (`prev1`) vs. robbing it (`prev2 + money`).
- `prev2 = prev1; prev1 = curr;` shifts the two-state rolling window forward by one house. Update order matters — `prev2` must capture the old `prev1` before `prev1` is overwritten.
- `return prev1;` returns the maximum loot after processing all houses.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — a single range-based `for` loop visits each of the `n` houses once and performs `O(1)` work per house.
- **Space Complexity:** `O(1)` — only three integer variables (`prev2`, `prev1`, `curr`) are allocated regardless of input size.

## J. Key Learnings

- **Main DSA Concept:** 1D Linear DP with constant-space state compression (take-or-skip pattern).
- **Key Observation:** When a recurrence only depends on the last two states (`dp[i - 1]` and `dp[i - 2]`), you can replace the `O(n)` array with two rolling variables.
- **Common Mistakes:**
  - Greedily picking the largest element first or alternating odd/even indices (fails on `[2, 1, 1, 2]`, where the answer is `2 + 2 = 4`).
  - Updating `prev1 = curr` before `prev2 = prev1`, which loses the previous value.
- **When to Reuse This Pattern:** Anytime choices along a sequence forbid picking adjacent elements or depend only on a fixed window of recent states (e.g., Climbing Stairs, Min Cost Climbing Stairs, Delete and Earn).
- **Similar Problems:**
  - [Maximum Product Subarray](https://leetcode.com/problems/maximum-product-subarray/) (Medium)
  - [House Robber II](https://leetcode.com/problems/house-robber-ii/) (Medium)
  - [Paint House](https://leetcode.com/problems/paint-house/) (Medium)
  - [Paint Fence](https://leetcode.com/problems/paint-fence/) (Medium)
