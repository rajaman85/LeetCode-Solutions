# 322. Coin Change

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 322 |
| **Title** | Coin Change |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Dynamic Programming (Unbounded Knapsack), Breadth-First Search |
| **LeetCode URL** | [https://leetcode.com/problems/coin-change/](https://leetcode.com/problems/coin-change/) |
| **C++ Solution** | [0322-coin-change.cpp](./0322-coin-change.cpp) |
| **Interactive Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?**
  - An integer array `coins` of available coin denominations (infinite supply of each).
  - A target non-negative integer `amount`.
- **What do we need to find?** The **minimum number of coins** needed to sum up to `amount`.
- **Constraints & rules:**
  - If no combination of coins can make `amount`, return `-1`.
  - `1 <= coins.length <= 12`
  - `1 <= coins[i] <= 2^31 - 1`
  - `0 <= amount <= 10^4`
- **Expected output:** A single integer (minimum coin count, or `-1` if impossible).

## C. Examples

### Example 1

```text
Input: coins = [1,2,5], amount = 11
Output: 3
Explanation: 11 = 5 + 5 + 1
```

### Example 2

```text
Input: coins = [2], amount = 3
Output: -1
```

### Example 3

```text
Input: coins = [1], amount = 0
Output: 0
```

**Why Example 2 gives -1 and Example 3 gives 0:** With only denomination `2`, you can only form even totals, so `3` is impossible. For `amount = 0`, you need `0` coins.

## D. Brute Force Approach

Recursively try subtracting every coin from `amount`:

```text
solve(rem) = 1 + min(solve(rem - coin)) for all coin <= rem
```

- **Time Complexity:** `O(n^amount)` in the worst case (where `n = coins.length`) — massive exponential branching.
- **Space Complexity:** `O(amount)` — maximum recursion depth (when using coin `1`).
- **Why optimize?** The same remaining amounts are solved repeatedly (for example, `11 - 1 - 2` and `11 - 2 - 1` both ask for `solve(8)`). Also note why **greedy fails**: for `coins = [1, 3, 4]` and `amount = 6`, greedy picks `4 + 1 + 1` (3 coins), whereas optimal is `3 + 3` (2 coins)!

## E. Optimized Approach

### Main Observation (Bottom-Up Unbounded Knapsack DP)

Define `dp[i]` as the **minimum number of coins** required to make exact amount `i`.

- **Base case:** `dp[0] = 0` (zero coins make amount `0`).
- **Sentinel value:** Initialize `dp[1..amount]` to `amount + 1`. Why `amount + 1`? Even if every coin has value `1`, you can never use more than `amount` coins to reach `amount`. So `amount + 1` cleanly represents "infinity / unreachable" **without** risking `INT_MAX + 1` integer overflow!
- **Transition:** For each amount `i` from `1` to `amount`, try every coin `c` with `c <= i`:

```text
dp[i] = min(dp[i], dp[i - c] + 1)
```

- **Final answer:** If `dp[amount] > amount`, it was never reached, so return `-1`; otherwise return `dp[amount]`.

### Beginner Intuition

Build the answer from `0` up to `amount` like filling out a cheat sheet. To make `$i`, imagine placing one coin `c` into the pile and looking up the already-solved best way to make `$(i - c)`. Take the smallest answer across all coins.

*(Note: A BFS treating amounts `0..amount` as graph nodes also works in the same worst-case complexity, and finds the answer as soon as `amount` is popped — nice alternative when `amount` is large and coin counts are small.)*

## F. Step-by-Step Dry Run

Trace on **Example 1**: `coins = [1, 2, 5]`, `amount = 11` (sentinel = `12`).

| Amount `i` | Check `c = 1` (`dp[i-1]+1`) | Check `c = 2` (`dp[i-2]+1`) | Check `c = 5` (`dp[i-5]+1`) | Final `dp[i]` | Best coin combo |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `0` | — | — | — | `0` | `[]` |
| `1` | `dp[0]+1 = 1` | skip (`2 > 1`) | skip (`5 > 1`) | `1` | `[1]` |
| `2` | `dp[1]+1 = 2` | `dp[0]+1 = 1` | skip | `1` | `[2]` |
| `3` | `dp[2]+1 = 2` | `dp[1]+1 = 2` | skip | `2` | `[2, 1]` |
| `4` | `dp[3]+1 = 3` | `dp[2]+1 = 2` | skip | `2` | `[2, 2]` |
| `5` | `dp[4]+1 = 3` | `dp[3]+1 = 3` | `dp[0]+1 = 1` | `1` | `[5]` |
| `6` | `dp[5]+1 = 2` | `dp[4]+1 = 3` | `dp[1]+1 = 2` | `2` | `[5, 1]` |
| `7` | `dp[6]+1 = 3` | `dp[5]+1 = 2` | `dp[2]+1 = 2` | `2` | `[5, 2]` |
| `8` | `dp[7]+1 = 3` | `dp[6]+1 = 3` | `dp[3]+1 = 3` | `3` | `[5, 2, 1]` |
| `9` | `dp[8]+1 = 4` | `dp[7]+1 = 3` | `dp[4]+1 = 3` | `3` | `[5, 2, 2]` |
| `10` | `dp[9]+1 = 4` | `dp[8]+1 = 4` | `dp[5]+1 = 2` | `2` | `[5, 5]` |
| `11` | `dp[10]+1 = 3` | `dp[9]+1 = 4` | `dp[6]+1 = 3` | `3` | `[5, 5, 1]` |

Since `dp[11] = 3 <= 11`, return **`3`**.

## G. Visual Explanation

```mermaid
flowchart TD
    Init["dp[0] = 0, dp[1..amount] = amount + 1"] --> LoopI["For amount i = 1 to amount"]
    LoopI --> LoopC["For each coin in coins"]
    LoopC --> Check{"coin <= i?"}
    Check -->|"Yes"| Update["dp[i] = min(dp[i], dp[i - coin] + 1)"]
    Check -->|"No"| Skip["Skip coin (avoids negative index & overflow)"]
    Update --> Next["Continue loops"]
    Skip --> Next
    Next --> Ans{"dp[amount] > amount?"}
    Ans -->|"Yes"| Neg["Return -1"]
    Ans -->|"No"| Ok["Return dp[amount]"]
```

Every `dp[i]` pulls from smaller already-computed amounts `i - coin`, reusing coins freely because the loop moves left to right.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 322. Coin Change
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Bottom-up unbounded knapsack DP over amounts
 * Time Complexity: O(amount * n)
 * Space Complexity: O(amount)
 * Link: https://leetcode.com/problems/coin-change/
 */

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, amount + 1);
        dp[0] = 0;

        for (int i = 1; i <= amount; i++) {
            for (int coin : coins) {
                if (coin <= i) {
                    dp[i] = min(dp[i], dp[i - coin] + 1);
                }
            }
        }

        return dp[amount] > amount ? -1 : dp[amount];
    }
};
```

### Code Breakdown

- `vector<int> dp(amount + 1, amount + 1);` fills every entry with a safe "infinity" sentinel (`amount + 1` never overflows when `+ 1` is added, unlike `INT_MAX`).
- `dp[0] = 0;` sets the base case (and handles `amount == 0` automatically since the `for` loop does not run).
- `if (coin <= i)` safely guards against both negative indices and huge coin values (up to `2^31 - 1`).
- `dp[i] = min(dp[i], dp[i - coin] + 1);` takes the best result using the current coin as the last coin added.
- `return dp[amount] > amount ? -1 : dp[amount];` converts unreachable sentinel values back to `-1`.

## I. Complexity Analysis

- **Time Complexity:** `O(amount * n)` — outer loop runs `amount` times and inner loop checks all `n` coins (`coins.size()`).
- **Space Complexity:** `O(amount)` — the 1D `dp` vector stores `amount + 1` integers.

## J. Key Learnings

- **Main DSA Concept:** Unbounded Knapsack / Minimum-Count DP.
- **Key Observation:** Using `amount + 1` as the unreachable sentinel prevents `INT_MAX + 1` overflow completely.
- **Common Mistakes:**
  - Trying a greedy algorithm (always pick the largest coin) — fails for coin systems like `[1, 3, 4]`, `amount = 6`.
  - Initializing `dp` with `INT_MAX` and doing `dp[i - coin] + 1` without checking, causing signed integer overflow.
  - Forgetting to return `-1` when `dp[amount]` remains unreachable.
- **When to Reuse This Pattern:** Anytime you build a target value using an unlimited supply of items and want the minimum count, maximum value, or number of ways (e.g., Coin Change II, Perfect Squares, Combination Sum IV).
- **Similar Problems:**
  - [Minimum Cost For Tickets](https://leetcode.com/problems/minimum-cost-for-tickets/) (Medium)
  - [Maximum Value of K Coins From Piles](https://leetcode.com/problems/maximum-value-of-k-coins-from-piles/) (Hard)
  - [Minimum Number of Operations to Convert Time](https://leetcode.com/problems/minimum-number-of-operations-to-convert-time/) (Easy)
  - [Minimum Cost to Split an Array](https://leetcode.com/problems/minimum-cost-to-split-an-array/) (Hard)
