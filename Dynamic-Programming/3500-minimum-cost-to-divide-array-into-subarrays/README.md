# 3500. Minimum Cost to Divide Array Into Subarrays

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem #** | 3500 |
| **Title** | Minimum Cost to Divide Array Into Subarrays |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, Dynamic Programming, Prefix Sum, Partition DP (and Convex Hull Trick / Li Chao Tree) |
| **LeetCode URL** | [Minimum Cost to Divide Array Into Subarrays](https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/) |
| **C++ Solution** | [3500-minimum-cost-to-divide-array-into-subarrays.cpp](./3500-minimum-cost-to-divide-array-into-subarrays.cpp) |

---

## B. Understand the Problem

- **What is given?**
  - Two integer arrays `nums` and `cost` of equal length `n` (`1 <= n <= 1000`).
  - A positive integer `k`.
- **What to find?** The **minimum total cost** achievable by partitioning `nums` (and correspondingly `cost`) into one or more contiguous subarrays.
- **Conditions:**
  - If the $i$-th subarray (1-indexed: `i = 1, 2, ...`) covers indices `[l..r]`, its cost is:
    `(nums[0] + nums[1] + ... + nums[r] + k * i) * (cost[l] + cost[l + 1] + ... + cost[r])`
  - Notice the first factor uses the **prefix sum from `0` to `r`** (not `l` to `r`!), plus `k` multiplied by the subarray's 1-based position `i`.
- **Expected output:** A 64-bit integer (`long long`) giving the minimum possible total cost.

---

## C. Examples

### Example 1
```text
Input: nums = [3,1,4], cost = [4,6,6], k = 1

Output: 110

Explanation:

The minimum total cost possible can be achieved by dividing nums into subarrays [3, 1] and [4].

- The cost of the first subarray [3,1] is (3 + 1 + 1 * 1) * (4 + 6) = 50.

- The cost of the second subarray [4] is (3 + 1 + 4 + 1 * 2) * 6 = 60.
```
Total = `50 + 60 = 110`.

### Example 2
```text
Input: nums = [4,8,5,1,14,2,2,12,1], cost = [7,2,8,4,2,2,1,1,2], k = 7

Output: 985

Explanation:

The minimum total cost possible can be achieved by dividing nums into subarrays [4, 8, 5, 1], [14, 2, 2], and [12, 1].

- The cost of the first subarray [4, 8, 5, 1] is (4 + 8 + 5 + 1 + 7 * 1) * (7 + 2 + 8 + 4) = 525.

- The cost of the second subarray [14, 2, 2] is (4 + 8 + 5 + 1 + 14 + 2 + 2 + 7 * 2) * (2 + 2 + 1) = 250.

- The cost of the third subarray [12, 1] is (4 + 8 + 5 + 1 + 14 + 2 + 2 + 12 + 1 + 7 * 3) * (1 + 2) = 210.
```
Total = `525 + 250 + 210 = 985`.

### Constraints
- `1 <= nums.length <= 1000`
- `cost.length == nums.length`
- `1 <= nums[i], cost[i] <= 1000`
- `1 <= k <= 1000`

---

## D. Brute Force Approach

1. A standard DP that tracks both the current start index `i` and the subarray order `m` (`dp[i][m]` = min cost to split `nums[i..n-1]` starting at the `m`-th subarray) tries every end index `j >= i`:
   `dp[i][m] = min_{j >= i} ((prefixNums[j+1] + k * m) * (prefixCost[j+1] - prefixCost[i]) + dp[j+1][m+1])`
   *(Or worse, recursive splitting tries all $2^{n-1}$ cut sets.)*

- **Time Complexity:** $O(n^3)$ for the naive `(i, m)` DP (or $O(2^n)$ for raw recursion).
- **Space Complexity:** $O(n^2)$ for `dp[i][m]`.
- **Why optimization is needed:** With `n = 1000`, $n^3 = 10^9$ is way too slow! We must eliminate the subarray-order dimension `m`.

---

## E. Optimized Approach

- **Main Observation (The "Future Cost" / Penalty-Shift Trick):**
  Look closely at the `k * m` term across every subarray in a partition:
  - The **1st** subarray pays `1 * k * sumCost(subarray 1)`.
  - The **2nd** subarray pays `2 * k * sumCost(subarray 2)` — that's `+1 * k` for starting subarray 1, **plus** `+1 * k` for starting subarray 2!
  - In general, **starting a new subarray at index `i`** adds **`+k`** to the multiplier of subarray `[i..j]` **and every subarray after it**—covering the entire suffix `[i..n-1]`!
  - Therefore, its total `k`-contribution is simply:
    **`k * (cost[i] + cost[i + 1] + ... + cost[n - 1]) = k * (prefixCost[n] - prefixCost[i])`**
  - That term is **completely independent of `m`** (how many subarrays came before `i`)!
- **1D Bottom-Up DP Recurrence:**
  Define `dp[i]` = minimum cost to partition the suffix `[i..n-1]` (with the `k`-penalty shifted onto each cut point `i`).
  - Base case: `dp[n] = 0`.
  - Transition (`i` from `n - 1` down to `0`):
    ```text
    dp[i] = min over j in [i..n-1] of:
        prefixNums[j + 1] * (prefixCost[j + 1] - prefixCost[i])
      + k * (prefixCost[n] - prefixCost[i])
      + dp[j + 1]
    ```
- **Data Structures:** Two `long long` prefix-sum arrays (`prefixNums`, `prefixCost`) of size `n + 1`, plus a 1D `dp` array of size `n + 1`.
- **Even Faster Textbook Alternative:** Since `prefixNums` and `prefixCost` are strictly increasing (all `nums[i], cost[i] >= 1`), the recurrence rearranges into a linear form over `j`, allowing **Convex Hull Trick (CHT)** or a **Li Chao Tree** to optimize the transition from $O(n^2)$ down to $O(n)$ or $O(n \log n)$. For `n <= 1000`, this submitted $O(n^2)$ solution performs only $\approx 5 \times 10^5$ operations—super clean and fast!

---

## F. Step-by-Step Dry Run

Trace on **Example 1**: `nums = [3, 1, 4], cost = [4, 6, 6], k = 1` (`n = 3`).

- `prefixNums = [0, 3, 4, 8]`
- `prefixCost = [0, 4, 10, 16]`
- Initial `dp = [INF, INF, INF, 0]`

| `i` | `j` | `subNums` (`prefixNums[j+1]`) | `subCost` (`pC[j+1] - pC[i]`) | `k * suffixCost` (`1 * (16 - pC[i])`) | `dp[j+1]` | `current` | Running `dp[i]` |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `2` | `2` | `8` | `16 - 10 = 6` | `1 * 6 = 6` | `0` | `8*6 + 6 + 0 = 54` | **`54`** |
| `1` | `1` | `4` | `10 - 4 = 6` | `1 * 12 = 12` | `54` | `4*6 + 12 + 54 = 90` | **`90`** |
| `1` | `2` | `8` | `16 - 4 = 12` | `1 * 12 = 12` | `0` | `8*12 + 12 + 0 = 108` | `90` |
| `0` | `0` | `3` | `4 - 0 = 4` | `1 * 16 = 16` | `90` | `3*4 + 16 + 90 = 118` | `118` |
| `0` | `1` | `4` | `10 - 0 = 10` | `1 * 16 = 16` | `54` | `4*10 + 16 + 54 = 110` | **`110`** |
| `0` | `2` | `8` | `16 - 0 = 16` | `1 * 16 = 16` | `0` | `8*16 + 16 + 0 = 144` | `110` |

- Final answer: `dp[0] = 110` (chosen split: `[0..1]` then `[2..2]`, matching `[3, 1]` and `[4]`).
- Notice how the shifted `k`-terms sum identically: `1 * (4+6+6) + 1 * 6 = 16 + 6 = 22`, which equals the original `1 * (4+6) + 2 * 6 = 10 + 12 = 22`!

---

## G. Visual Explanation

```mermaid
flowchart TD
    A["Build prefixNums[0..n] and prefixCost[0..n]"] --> B["Init dp[0..n-1] = LLONG_MAX, dp[n] = 0"]
    B --> C["Loop i from n - 1 down to 0"]
    C --> D["Loop j from i to n - 1"]
    D --> E["cost_ij = pNums[j+1] * (pCost[j+1] - pCost[i])"]
    E --> F["penalty_i = k * (pCost[n] - pCost[i])"]
    F --> G["dp[i] = min(dp[i], cost_ij + penalty_i + dp[j+1])"]
    G --> D
    D -->|"j finished"| C
    C -->|"i finished"| H["Return dp[0]"]
```

**Walkthrough:** Charging `+k * suffixCost[i]` right when a subarray starts at `i` distributes the `k * order` factor evenly across all future elements, collapsing a 3D/cubic DP into a clean 1D quadratic loop.

---

## H. C++ Solution

```cpp
/*
 * Problem: 3500. Minimum Cost to Divide Array Into Subarrays
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Prefix sums with bottom-up O(n^2) partition DP
 * Time Complexity: O(n^2)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/
 */

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> prefixNums(n + 1, 0);
        vector<long long> prefixCost(n + 1, 0);

        for (int i = 0; i < n; i++) {
            prefixNums[i + 1] = prefixNums[i] + nums[i];
            prefixCost[i + 1] = prefixCost[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[n] = 0;

        for (int i = n - 1; i >= 0; i--) {
            for (int j = i; j < n; j++) {
                long long current =
                    prefixNums[j + 1] * (prefixCost[j + 1] - prefixCost[i])
                    + 1LL * k * (prefixCost[n] - prefixCost[i])
                    + dp[j + 1];

                dp[i] = min(dp[i], current);
            }
        }

        return dp[0];
    }
};
```

### Code Breakdown
- **`prefixNums` and `prefixCost`** — Standard 1-indexed prefix sums in `long long` for $O(1)$ range sum queries.
- **`vector<long long> dp(n + 1, LLONG_MAX); dp[n] = 0;`** — Bottom-up table filling from right to left so `dp[j + 1]` is always already finite and computed when referenced.
- **`1LL * k * (prefixCost[n] - prefixCost[i])`** — Shifts the `k * order` penalty of every subsequent subarray onto the start index `i` of the current subarray. (Using `1LL` ensures 64-bit multiplication.)
- **Overflow Safety:** Maximum `prefixNums[n] = 10^6`, `prefixCost[n] = 10^6`, so the maximum product is `10^12`, comfortably below `LLONG_MAX ≈ 9.22 * 10^18`.

---

## I. Complexity Analysis

- **Time Complexity: $O(n^2)$**
  Two nested loops examine all pairs `0 <= i <= j < n` with $O(1)$ work per pair (~$5 \times 10^5$ iterations for `n = 1000`). *(Note: Can be further optimized to $O(n \log n)$ / $O(n)$ with Li Chao Tree or Convex Hull Trick if `n` were larger.)*
- **Space Complexity: $O(n)$**
  Stores three 1D vectors (`prefixNums`, `prefixCost`, and `dp`), each of length `n + 1`.

---

## J. Key Learnings

- **Main DSA Concept:** Partition DP + **Future Cost (Penalty-Shift) Trick**.
- **Key Observation:** Whenever each new group adds a fixed increment `+k` to a multiplier on all *remaining* elements, you can charge `k * suffixSum` up front and delete the group-count dimension from your DP state!
- **Common Mistakes:**
  - Keeping an explicit `groupIndex` state (`O(n^3)` → TLE).
  - Forgetting `1LL * k * ...` or using `int` for prefix sums (products hit `10^12`).
  - Multiplying `prefixNums[j + 1] - prefixNums[i]` instead of `prefixNums[j + 1]` (re-read the problem carefully: `nums` starts at index `0`!).
- **When to Reuse This Pattern:** Batching/splitting DP problems with a per-batch delay cost `k` (famous classic: *Batch Scheduling / Print Neatly / Minimum Cost to Split an Array*).
- **Similar Problems:**
  - [Minimum Cost to Split an Array](https://leetcode.com/problems/minimum-cost-to-split-an-array/) (Hard)
