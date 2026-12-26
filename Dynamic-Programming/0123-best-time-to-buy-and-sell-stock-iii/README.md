# 123. Best Time to Buy and Sell Stock III

## A. Problem Overview

- **Problem Number:** 123
- **Title:** Best Time to Buy and Sell Stock III
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Dynamic Programming
- **LeetCode URL:** https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/
- **Solution Code:** [0123-best-time-to-buy-and-sell-stock-iii.cpp](./0123-best-time-to-buy-and-sell-stock-iii.cpp)

---

## B. Understand the Problem

- **What is given?** An array `prices` where `prices[i]` is the stock price on day `i`.
- **What do we need to find?** The **maximum profit** possible by completing **at most 2 transactions** (each transaction is one buy followed by one sell).
- **Conditions / Rules:**
  - You cannot hold more than one share at a time (you must **sell** the first stock before you **buy** the second).
  - You may complete 0, 1, or 2 transactions — whichever yields the highest profit.
  - `1 <= prices.length <= 10^5`, `0 <= prices[i] <= 10^5`.
- **Expected output:** A single integer — the maximum achievable profit (`0` if no profitable trade exists).

---

## C. Examples

### Example 1

```
Input: prices = [3,3,5,0,0,3,1,4]
Output: 6
Explanation: Buy on day 4 (price = 0) and sell on day 6 (price = 3), profit = 3-0 = 3.
Then buy on day 7 (price = 1) and sell on day 8 (price = 4), profit = 4-1 = 3.
```

### Example 2

```
Input: prices = [1,2,3,4,5]
Output: 4
Explanation: Buy on day 1 (price = 1) and sell on day 5 (price = 5), profit = 5-1 = 4.
Note that you cannot buy on day 1, buy on day 2 and sell them later, as you are engaging multiple transactions at the same time. You must sell before buying again.
```

### Example 3

```
Input: prices = [7,6,4,3,1]
Output: 0
Explanation: In this case, no transaction is done, i.e. max profit = 0.
```

### Constraints

- `1 <= prices.length <= 10^5`
- `0 <= prices[i] <= 10^5`

---

## D. Brute Force Approach

Split the array at every possible divider index `k` (`0..n-1`): find the best single-transaction profit in `prices[0..k]` and the best single-transaction profit in `prices[k+1..n-1]`, and take the maximum sum. (Or recursively track `(day, holding, transactionsLeft)` without memoization.)

- **Time Complexity:** `O(n^2)` with naive splitting at every `k` (or `O(2^n)` with raw recursion).
- **Space Complexity:** `O(1)` for naive splitting (`O(n)` for recursion).
- **Why optimization is needed:** With `n = 10^5`, `O(n^2)` is roughly `10^10` operations and times out.

---

## E. Optimized Approach

- **Core Observation (4-State Profit Machine):** As you walk forward day by day, there are only **4 possible financial states** after completing part of up to 2 transactions. Track the **maximum cash balance** (profit so far) in each state:
  1. `buy1`: Best balance after completing the **1st buy** (you spent `price`, so start negative: `-price`).
  2. `sell1`: Best balance after completing the **1st sell** (`buy1 + price`).
  3. `buy2`: Best balance after completing the **2nd buy**, reinvesting profit from the 1st sale (`sell1 - price`).
  4. `sell2`: Best balance after completing the **2nd sell** (`buy2 + price`).
- **Why One Pass Works:** Because each state feeds sequentially into the next, we can buy and sell on the same day at net `0` profit — which seamlessly allows "at most 2" transactions (0 or 1 real transaction automatically propagates into `sell2`!).
- **Beginner Intuition:** Think of `buy1` as "cheapest first purchase" (maximizing `-price` = minimizing `price`), `sell1` as "best profit from 1 trade," `buy2` as "using your 1st-trade winnings as a discount toward a 2nd buy," and `sell2` as "final cash after 2 trades."
- **Overflow Safety Note:** `buy1` and `buy2` are initialized to `INT_MIN`. This is completely safe here because `prices[i] >= 0`, so on day 0: `buy1` becomes `-price` (never negative overflow) before `buy1 + price` is evaluated, and `buy2` becomes `0 - price = -price` before `buy2 + price` is evaluated.
- **Alternative `O(n)` Approach:** A classic prefix/suffix DP stores `leftProfit[i]` (best 1 trade in `0..i`) and `rightProfit[i]` (best 1 trade in `i..n-1`) in `O(n)` space. The 4-state DP here achieves the same `O(n)` time with only `O(1)` space!

---

## F. Step-by-Step Dry Run

Using **Example 1**: `prices = [3, 3, 5, 0, 0, 3, 1, 4]`.

Initial values: `buy1 = INT_MIN`, `sell1 = 0`, `buy2 = INT_MIN`, `sell2 = 0`.

| Day | `price` | `buy1 = max(buy1, -p)` | `sell1 = max(sell1, buy1 + p)` | `buy2 = max(buy2, sell1 - p)` | `sell2 = max(sell2, buy2 + p)` |
| --- | --- | --- | --- | --- | --- |
| 1 | 3 | `-3` | `0` | `-3` | `0` |
| 2 | 3 | `-3` | `0` | `-3` | `0` |
| 3 | 5 | `-3` | `2` | `-3` | `2` |
| 4 | 0 | `0` | `2` | `2` | `2` |
| 5 | 0 | `0` | `2` | `2` | `2` |
| 6 | 3 | `0` | `3` | `2` | `5` |
| 7 | 1 | `0` | `3` | `2` | `5` |
| 8 | 4 | `0` | `4` | `2` | **6** |

Notice on Day 4 (`price = 0`), `buy2` jumps to `sell1 - 0 = 2` (it locks in the `2` profit? Wait — no, `sell1 = 2` came from buying at `3` and selling at `5`! Buying again at `0` keeps `2` profit in hand while holding a share bought at `0`, then selling at `3` gives `5`, and on Day 8 selling at `4` gives `2 + 4 = 6` — wait: actually buying at `0` and selling at `4` = `4`, plus `sell1 = 2` from `[3 -> 5]` = **`6`**! That's another optimal 2-trade solution with the exact same profit `6`: `[3 → 5] + [0 → 4] = 2 + 4 = 6`!).

**Final Output:** `sell2 = 6`.

---

## G. Visual Explanation

```mermaid
stateDiagram-v2
    [*] --> buy1: buy1 = max(buy1, -price)
    buy1 --> sell1: sell1 = max(sell1, buy1 + price)
    sell1 --> buy2: buy2 = max(buy2, sell1 - price)
    buy2 --> sell2: sell2 = max(sell2, buy2 + price)
    sell2 --> [*]
```

*Walkthrough:* Each price update tries advancing through the four transaction states in order. Every state keeps the highest net profit achievable so far, chaining profits from the first trade directly into the second.

---

## H. C++ Solution

```cpp
/*
 * Problem: 123. Best Time to Buy and Sell Stock III
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Constant-space 4-state DP tracking at most two transactions
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/
 */

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int buy1 = INT_MIN;
        int buy2 = INT_MIN;
        int sell1 = 0;
        int sell2 = 0;

        for (int price : prices) {
            buy1 = max(buy1, -price);
            sell1 = max(sell1, buy1 + price);
            buy2 = max(buy2, sell1 - price);
            sell2 = max(sell2, buy2 + price);
        }

        return sell2;
    }
};
```

### Line-by-Line Explanation

- `int buy1 = INT_MIN; int buy2 = INT_MIN;` — Buying costs money, so the initial best balance before seeing any day's price is negative infinity.
- `int sell1 = 0; int sell2 = 0;` — Doing zero transactions always guarantees profit `0`.
- `buy1 = max(buy1, -price);` — Either keep our cheapest 1st buy so far or buy today.
- `sell1 = max(sell1, buy1 + price);` — Either keep our best 1st-trade profit or sell today.
- `buy2 = max(buy2, sell1 - price);` — Either keep our best balance after a 2nd buy or start the 2nd buy today using `sell1` profit.
- `sell2 = max(sell2, buy2 + price);` — Either keep our best 2-trade profit or close the 2nd trade today.
- `return sell2;` — Holds the best profit using 0, 1, or 2 transactions.

---

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — A single linear pass over `prices` with 4 constant-time updates per day.
- **Space Complexity:** `O(1)` — Only four integer state variables are stored regardless of input size.

---

## J. Key Learnings

- **Main DSA Concept:** State-Machine Dynamic Programming (Rolling `O(1)` space).
- **Key Observation:** Reinvesting the first transaction's profit (`sell1 - price`) seamlessly merges two sequential trades into a single linear pass — and allowing same-day buy/sell eliminates special cases for 0 or 1 trade.
- **Common Mistakes:**
  - Initializing `buy1 = 0` or `buy2 = 0` instead of `INT_MIN` (would pretend you could buy a stock for free!).
  - Confusing "buy cost" with "profit balance" — writing `buy1 = min(buy1, price)` and then mixing signs in `sell1`.
  - Worrying about updating `sell1` before `buy2` in the same loop: it's valid here because buying and selling on the same day nets `0` profit, so it can never cheat!
- **When to Reuse This Pattern:** Anytime transactions are capped at a small constant `k` (`k = 2` here; generalizes directly to `buy[k]` / `sell[k]` for Stock IV).
- **Similar Problems:**
  - [Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) (Easy)
  - [Best Time to Buy and Sell Stock II](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/) (Medium)
  - [Best Time to Buy and Sell Stock IV](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/) (Hard)
  - [Maximum Sum of 3 Non-Overlapping Subarrays](https://leetcode.com/problems/maximum-sum-of-3-non-overlapping-subarrays/) (Hard)
