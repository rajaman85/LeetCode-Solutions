# 3530. Maximum Profit from Valid Topological Order in DAG

## A. Problem Overview

- **Problem:** 3530. Maximum Profit from Valid Topological Order in DAG
- **Difficulty:** Hard
- **Topics / Patterns:** Array, Dynamic Programming, Bit Manipulation, Graph Theory, Topological Sort, Bitmask
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/](https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/)
- **Published LeetCode Solution:** [Bitmask DP Visual Post](https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/solutions/8666556/c-bitmask-dp-prerequisite-masks-todays-d-509t/)
- **Solution File:** [3530-maximum-profit-from-valid-topological-order-in-dag.cpp](./3530-maximum-profit-from-valid-topological-order-in-dag.cpp)
- **Visual Walkthrough:** [visual.gif](./visual.gif)

## B. Understand the Problem

Given a Directed Acyclic Graph (DAG) with `n <= 22` nodes, directed prerequisite edges `[u, v]` (`u` must come before `v`), and node values `score[i]`, choose a valid topological ordering. Each node placed at 1-based position `pos` earns `score[i] * pos`. Return the **maximum possible total profit**.

## C. Examples

- **Example 1:** `n = 2, edges = [[0,1]], score = [2,3]` → **`8`** (`2*1 + 3*2`).
- **Example 2:** `n = 3, edges = [[0,1],[0,2]], score = [1,6,3]` → **`25`** (`[0,2,1]` gives `1*1 + 3*2 + 6*3 = 25`, beating `[0,1,2]` = `22`).

## D. Brute Force Approach

Enumerate all valid topological orderings via backtracking.

- **Time Complexity:** `O(n!)` — infeasible for `n = 22`.
- **Space Complexity:** `O(n)`.

## E. Optimized Approach

Encode the placed subset as a bitmask `mask` (`0..(1<<n)-1`) and precompute `need[v]` (bitmask of direct prerequisites `u` for edge `u -> v`):
1. Initialize `dp[total]` to `-1`, with `dp[0] = 0`.
2. Loop `mask` in increasing order (every valid transition produces `newMask > mask`).
3. `pos = __builtin_popcount((unsigned int)mask) + 1`.
4. For every unplaced node `i` with `(mask & need[i]) == need[i]`:
   `dp[mask | (1 << i)] = max(dp[mask | (1 << i)], dp[mask] + score[i] * pos)`.
5. Return `dp[(1 << n) - 1]`.

## F. Step-by-Step Dry Run

`n = 3, edges = [[0,1],[0,2]], score = [1,6,3]` (`need = [000, 001, 001]`):

| `mask` | `pos` | Valid next node `i` | Transition | `newMask` | `dp[newMask]` |
| :---: | :---: | :---: | :--- | :---: | :---: |
| `000` | `1` | `0` | `0 + 1*1` | `001` | `1` |
| `001` | `2` | `1` | `1 + 6*2` | `011` | `13` |
| `001` | `2` | `2` | `1 + 3*2` | `101` | `7` |
| `011` | `3` | `2` | `13 + 3*3` | `111` | `22` |
| `101` | `3` | `1` | `7 + 6*3` | `111` | **`25`** |

## G. Visual Explanation

![Synth-blueprint arcade bitmask DP animation for 3530](./visual.gif)

```mermaid
flowchart TD
    A["Build need[v] |= (1 << u) for each edge u -> v"] --> B["dp[0] = 0; loop mask = 0..(1<<n)-1"]
    B --> C["pos = popcount(mask) + 1"]
    C --> D["For unplaced i where (mask & need[i]) == need[i]"]
    D --> E["dp[mask | (1<<i)] = max(..., dp[mask] + score[i] * pos)"]
    E --> F["Return dp[(1<<n)-1]"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        int total = 1 << n;

        vector<int> need(n, 0);

        for (auto& e : edges) {
            need[e[1]] |= (1 << e[0]);
        }

        vector<int> dp(total, -1);
        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {
            if (dp[mask] == -1) continue;

            int pos = __builtin_popcount((unsigned int)mask) + 1;

            for (int i = 0; i < n; i++) {
                if (mask & (1 << i)) continue;

                if ((mask & need[i]) == need[i]) {
                    int newMask = mask | (1 << i);

                    dp[newMask] = max(
                        dp[newMask],
                        dp[mask] + score[i] * pos
                    );
                }
            }
        }

        return dp[total - 1];
    }
};
```

- Checking `(mask & need[i]) == need[i]` replaces topological `inDegree` bookkeeping with a single bitwise operation.

## I. Complexity Analysis

- **Time Complexity:** `O(n * 2^n)` — iterates over `2^n` masks and up to `n` candidate nodes per mask.
- **Space Complexity:** `O(2^n)` — stores `dp[1 << n]`.

## J. Key Learnings

- **Main Concept:** Bitmask DP with prerequisite masks whenever `n <= 22` and order affects cost.
- **Common Mistake:** Greedily picking the largest unlocked score early (fails when a smaller unlocked node unblocks a higher-value path or should yield a later multiplier).
