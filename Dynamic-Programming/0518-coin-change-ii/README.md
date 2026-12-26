# 518. Coin Change II

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem #** | 518 |
| **Title** | Coin Change II |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Dynamic Programming, Knapsack Problem, Complete (Unbounded) Knapsack |
| **LeetCode URL** | [Coin Change II](https://leetcode.com/problems/coin-change-ii/) |
| **C++ Solution** | [0518-coin-change-ii.cpp](./0518-coin-change-ii.cpp) |

---

## B. Understand the Problem

- **What is given?**
  - An integer array `coins` of unique coin denominations.
  - A target non-negative integer `amount`.
- **What to find?** The number of **distinct combinations** of coins that sum up to `amount`.
- **Conditions:**
  - You have an **infinite supply** of every coin denomination.
  - Order does **not** matter: `1 + 2` and `2 + 1` count as the **same** combination.
  - If `amount == 0`, there is exactly `1` way (use no coins).
  - If `amount` cannot be formed, return `0`.
  - The final answer is guaranteed to fit in a signed 32-bit integer.
- **Expected output:** A single integer giving the number of valid combinations.

---

## C. Examples

### Example 1
```text
Input: amount = 5, coins = [1,2,5]
Output: 4
Explanation: there are four ways to make up the amount:
5=5
5=2+2+1
5=2+1+1+1
5=1+1+1+1+1
```

### Example 2
```text
Input: amount = 3, coins = [2]
Output: 0
Explanation: the amount of 3 cannot be made up just with coins of 2.
```

### Example 3
```text
Input: amount = 10, coins = [10]
Output: 1
```

### Constraints
- `1 <= coins.length <= 300`
- `1 <= coins[i] <= 5000`
- All the values of `coins` are unique.
- `0 <= amount <= 5000`

---

## D. Brute Force Approach

1. Use recursion `dfs(index, remaining)` to decide how many times to use `coins[index]`.
2. Either skip `coins[index]` (`dfs(index + 1, remaining)`) or take one copy of `coins[index]` and stay at `index` (`dfs(index, remaining - coins[index])`).
3. Return `1` when `remaining == 0`, and `0` when `remaining < 0` or `index == coins.size()`.

- **Time Complexity:** Exponential in `amount` and `coins.length` (worst-case $O(2^{\text{amount}})$ when coin `1` is present).
- **Space Complexity:** $O(\text{amount} + n)$ recursion stack depth.
- **Why optimization is needed:** Many `(index, remaining)` pairs repeat heavily across different branches. Memoizing or tabulating eliminates duplicate work.

---

## E. Optimized Approach

- **Main Observation (Unbounded Knapsack — Combinations vs. Permutations):**
  - If we loop over **coins in the outer loop** and **amounts from `coin` to `amount` in the inner loop**, we consider each coin denomination in a fixed order. That guarantees `{1, 2}` is counted once (when processing coin `2` after coin `1`), never twice as both `1 + 2` and `2 + 1`.
  - Going **forward** (`i = coin` to `amount`) lets the same coin be reused multiple times in the same pass—turning 0/1 knapsack into **unbounded (complete) knapsack**.
- **Early GCD Pruning:**
  By Bézout's identity, any linear combination of `coins` is a multiple of `g = gcd(coins[0], coins[1], ..., coins[n-1])`. If `amount % g != 0`, no combination can exist, so we can immediately return `0`.
- **Overflow Guard with `unsigned long long`:**
  Even though LeetCode guarantees the *final* answer `dp[amount]` fits in a 32-bit signed `int`, intermediate states `dp[i]` for smaller unreachable/non-contributing sums can still exceed `INT_MAX` on adversarial test cases. Using `unsigned long long` avoids signed integer overflow UB.
- **Data Structures:** A 1D DP array `vector<unsigned long long> dp(amount + 1, 0)` where `dp[i]` stores the number of combinations summing to `i` using the coins processed so far.
- **Beginner Intuition:** Think of building a running recipe book—first count ways using only coin `1`, then update those counts by adding zero or more copies of coin `2`, and so on.

---

## F. Step-by-Step Dry Run

Trace on **Example 1**: `amount = 5, coins = [1, 2, 5]`.

1. **Base & GCD check:** `amount != 0`. `g = gcd(gcd(gcd(0, 1), 2), 5) = 1`. Since `5 % 1 == 0`, proceed.
2. **Initialize:** `dp = [1, 0, 0, 0, 0, 0]`.

| Outer `coin` | Inner `i` | Update `dp[i] += dp[i - coin]` | `dp[0..5]` after update |
| :---: | :---: | :--- | :--- |
| 1 | 1 | `dp[1] += dp[0]` → `0 + 1 = 1` | `[1, 1, 0, 0, 0, 0]` |
| 1 | 2 | `dp[2] += dp[1]` → `0 + 1 = 1` | `[1, 1, 1, 0, 0, 0]` |
| 1 | 3 | `dp[3] += dp[2]` → `0 + 1 = 1` | `[1, 1, 1, 1, 0, 0]` |
| 1 | 4 | `dp[4] += dp[3]` → `0 + 1 = 1` | `[1, 1, 1, 1, 1, 0]` |
| 1 | 5 | `dp[5] += dp[4]` → `0 + 1 = 1` | `[1, 1, 1, 1, 1, 1]` |
| 2 | 2 | `dp[2] += dp[0]` → `1 + 1 = 2` | `[1, 1, 2, 1, 1, 1]` |
| 2 | 3 | `dp[3] += dp[1]` → `1 + 1 = 2` | `[1, 1, 2, 2, 1, 1]` |
| 2 | 4 | `dp[4] += dp[2]` → `1 + 2 = 3` | `[1, 1, 2, 2, 3, 1]` |
| 2 | 5 | `dp[5] += dp[3]` → `1 + 2 = 3` | `[1, 1, 2, 2, 3, 3]` |
| 5 | 5 | `dp[5] += dp[0]` → `3 + 1 = 4` | `[1, 1, 2, 2, 3, 4]` |

- Final answer: `static_cast<int>(dp[5]) = 4`.

Quick check on **Example 2**: `amount = 3, coins = [2]`. `g = 2`, `3 % 2 = 1 != 0` → immediately returns `0` without allocating `dp`!

---

## G. Visual Explanation

```mermaid
flowchart TD
    A["Check amount == 0"] -->|Yes| B["Return 1"]
    A -->|No| C["Compute g = gcd of all coins"]
    C --> D{"amount % g != 0?"}
    D -->|Yes| E["Return 0 (impossible)"]
    D -->|No| F["Create dp[0..amount] = 0, dp[0] = 1"]
    F --> G["For each coin in coins"]
    G --> H["For i from coin to amount"]
    H --> I["dp[i] += dp[i - coin]"]
    I --> H
    H -->|"i > amount"| G
    G -->|"done"| J["Return dp[amount]"]
```

**Walkthrough:** Putting `coins` on the outside locks in a canonical coin order, preventing duplicate permutations. The forward inner loop lets each coin be used arbitrarily many times, while the upfront GCD check rejects impossible targets in $O(n)$ time.

---

## H. C++ Solution

```cpp
/*
 * Problem: 518. Coin Change II
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: GCD divisibility check plus 1D unbounded knapsack DP
 * Time Complexity: O(amount * n)
 * Space Complexity: O(amount)
 * Link: https://leetcode.com/problems/coin-change-ii/
 */

#include <vector>
#include <numeric>

using namespace std;

class Solution {
public:
    int change(int amount, vector<int>& coins) {
        if (amount == 0) return 1;

        int g = 0;
        for (int coin : coins) {
            g = gcd(g, coin);
        }
        if (amount % g != 0) return 0;

        vector<unsigned long long> dp(amount + 1, 0);
        dp[0] = 1;

        for (int coin : coins) {
            for (int i = coin; i <= amount; i++) {
                dp[i] += dp[i - coin];
            }
        }

        return static_cast<int>(dp[amount]);
    }
};
```

### Code Breakdown
- **`if (amount == 0) return 1;`** — Empty combination is the single valid way to make 0.
- **`g = gcd(g, coin);` (from `<numeric>`, C++17)** — Computes the greatest common divisor of all denominations. Since `coins.length >= 1` and `coins[i] >= 1`, `g >= 1` always (no divide-by-zero risk).
- **`if (amount % g != 0) return 0;`** — Rejects unreachable amounts in $O(n)$ before running DP.
- **`vector<unsigned long long> dp(amount + 1, 0); dp[0] = 1;`** — Uses 64-bit unsigned storage to prevent signed overflow on intermediate states that never contribute to `dp[amount]`.
- **Nested loops (`coin` outer, `i` forward inner)** — Counts unique *combinations* with unlimited coin reuse.

---

## I. Complexity Analysis

- **Time Complexity: $O(\text{amount} \cdot n)$**
  Where $n = \text{coins.size()}$. The GCD loop takes $O(n \log M)$ (negligible compared to DP, where $M = \max(\text{coins})$). The DP visits up to `amount` states per coin.
- **Space Complexity: $O(\text{amount})$**
  Only one 1D array of size `amount + 1` is allocated.

---

## J. Key Learnings

- **Main DSA Concept:** Complete (Unbounded) Knapsack — counting combinations.
- **Key Observation:** Loop order defines what you count:
  - `coins` outer, `amount` inner → **combinations** (LeetCode 518).
  - `amount` outer, `coins` inner → **permutations** (LeetCode 377).
- **Common Mistakes:**
  - Swapping the two loops and accidentally counting `1+2` and `2+1` separately.
  - Using signed `int` for `dp` (which can trigger signed overflow on intermediate sums in strict C++ sanitizers/tests).
  - Forgetting `dp[0] = 1`.
  - Using `std::gcd` without C++17 (or without `#include <numeric>`).
- **Note / Caveat:** Even `unsigned long long` can theoretically wrap on an unreachable intermediate sum `dp[i]` when `coins` has many small values (though wait—if `g` divides `amount`, smaller unreachable values still exist, e.g., coins `[2, 3, 4, ...]` with large amount where intermediate counts exceed $2^{64}$ is extremely rare; this passes LeetCode's suite cleanly, and `gcd` eliminates the simplest impossible cases).
- **Similar Problems:**
  - [Maximum Value of K Coins From Piles](https://leetcode.com/problems/maximum-value-of-k-coins-from-piles/) (Hard)
  - [Number of Ways to Earn Points](https://leetcode.com/problems/number-of-ways-to-earn-points/) (Hard)
  - [Count of Sub-Multisets With Bounded Sum](https://leetcode.com/problems/count-of-sub-multisets-with-bounded-sum/) (Hard)
  - [Length of the Longest Subsequence That Sums to Target](https://leetcode.com/problems/length-of-the-longest-subsequence-that-sums-to-target/) (Medium)
