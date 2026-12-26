# 416. Partition Equal Subset Sum

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 416 |
| **Title** | Partition Equal Subset Sum |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Dynamic Programming (0/1 Knapsack / Subset Sum) |
| **LeetCode URL** | [https://leetcode.com/problems/partition-equal-subset-sum/](https://leetcode.com/problems/partition-equal-subset-sum/) |
| **C++ Solution** | [0416-partition-equal-subset-sum.cpp](./0416-partition-equal-subset-sum.cpp) |
| **Interactive Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** An integer array `nums` of positive integers.
- **What do we need to find?** Whether `nums` can be split into **two subsets** with **equal sum**.
- **Constraints & rules:**
  - Every element of `nums` must belong to exactly one of the two subsets.
  - `1 <= nums.length <= 200`
  - `1 <= nums[i] <= 100`
- **Expected output:** `true` if a valid equal-sum partition exists, `false` otherwise.

## C. Examples

### Example 1

```text
Input: nums = [1,5,11,5]
Output: true
Explanation: The array can be partitioned as [1, 5, 5] and [11].
```

### Example 2

```text
Input: nums = [1,2,3,5]
Output: false
Explanation: The array cannot be partitioned into equal sum subsets.
```

**Why Example 2 gives false:** The total sum is `1 + 2 + 3 + 5 = 11`, which is **odd**. It is impossible to divide an odd integer evenly into two whole-number sums!

## D. Brute Force Approach

For each element, either include it in Subset A or exclude it (putting it in Subset B). Recursively check if Subset A ever reaches `sum / 2`.

- **Time Complexity:** `O(2^n)` — two choices per element.
- **Space Complexity:** `O(n)` — recursion stack depth.
- **Why optimize?** With `n` up to `200`, `2^200` is impossible. Yet the possible target sum is at most `(200 * 100) / 2 = 10,000` — tiny!

## E. Optimized Approach

### Main Observation (Reduction to 0/1 Knapsack Subset Sum)

1. Compute the total `sum`. If `sum` is **odd**, return `false` immediately.
2. Otherwise, set `target = sum / 2`. If we can find **one** subset summing to `target`, the leftover elements automatically sum to `target` as well!

This is the classic **0/1 Knapsack (Subset Sum)** problem.

### Space-Optimized 1D Boolean DP

Define `dp[j]` = *"can we form exact sum `j` using a subset of the numbers processed so far?"*

- Base case: `dp[0] = true` (empty subset always makes sum `0`).
- All other `dp[1..target] = false`.
- For each `num` in `nums`, loop `j` **backwards** from `target` down to `num`:

```text
dp[j] = dp[j] || dp[j - num]
```

### Why Iterate Backwards?

Looping `j` from `target` down to `num` ensures `dp[j - num]` still reflects the state **before** considering the current `num`. If you looped forwards (`num` up to `target`), you could accidentally reuse the same element multiple times (turning 0/1 Knapsack into Unbounded Knapsack — for example, `[3, 1]` with `target = 2` would falsely use `1` twice!).

### Beginner Intuition

Keep a checklist of reachable sums from `0` to `target`. Whenever a new number `num` arrives, every sum `s` already checked off lets you also check off `s + num`. Reading the checklist from right to left keeps each new check from triggering a chain reaction using the same number twice.

*(Minor optional speedup: you can also return `true` early inside the loop the moment `dp[target]` becomes `true`, or return `false` if any element exceeds `target`. For bit-level speed in C++, `std::bitset<10001>` can reduce runtime by ~64× via bit shifts `dp |= dp << num`.)*

## F. Step-by-Step Dry Run

Trace on **Example 1**: `nums = [1, 5, 11, 5]`

- `sum = 1 + 5 + 11 + 5 = 22` (even) → `target = 11`.
- Init: `dp[0] = T`, `dp[1..11] = F`.

| After processing `num` | `j` range (backward) | Newly flipped `true` indices | Reachable sums (`dp[j] == true`) | `dp[11]` |
| :--- | :--- | :--- | :--- | :--- |
| Init | — | `0` | `{0}` | `false` |
| `1` | `11 → 1` | `1` (from `0`) | `{0, 1}` | `false` |
| `5` | `11 → 5` | `6` (from `1`), `5` (from `0`) | `{0, 1, 5, 6}` | `false` |
| `11` | `11 → 11` | `11` (from `0`) | `{0, 1, 5, 6, 11}` | **`true`** |
| `5` | `11 → 5` | `10` (from `5`) | `{0, 1, 5, 6, 10, 11}` | **`true`** |

Final return value: `dp[11] = true`.

## G. Visual Explanation

```mermaid
flowchart TD
    S["sum = accumulate(nums)"] --> Odd{"sum % 2 != 0?"}
    Odd -->|"Yes"| No["Return false"]
    Odd -->|"No"| Init["target = sum / 2, dp[0] = true, dp[1..target] = false"]
    Init --> Outer["For each num in nums"]
    Outer --> Inner["For j = target DOWN TO num (0/1 rule)"]
    Inner --> Trans["dp[j] = dp[j] || dp[j - num]"]
    Trans --> Done["Return dp[target]"]
```

Iterating `j` from `target` down to `num` enforces that each element in `nums` is used **at most once**.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 416. Partition Equal Subset Sum
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Space-optimized 1D 0/1 knapsack boolean DP
 * Time Complexity: O(n * sum)
 * Space Complexity: O(sum)
 * Link: https://leetcode.com/problems/partition-equal-subset-sum/
 */

class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int sum = accumulate(nums.begin(), nums.end(), 0);

        if (sum % 2 != 0) return false;

        int target = sum / 2;
        vector<bool> dp(target + 1, false);
        dp[0] = true;

        for (int num : nums) {
            for (int j = target; j >= num; j--) {
                dp[j] = dp[j] || dp[j - num];
            }
        }

        return dp[target];
    }
};
```

### Code Breakdown

- `accumulate(nums.begin(), nums.end(), 0)` computes the total sum cleanly using `<numeric>`.
- `if (sum % 2 != 0) return false;` immediately rules out odd totals.
- `vector<bool> dp(target + 1, false); dp[0] = true;` creates a space-efficient bit-packed boolean array initialized with sum `0` reachable.
- The backward inner loop `for (int j = target; j >= num; j--)` prevents reusing the current `num` multiple times in the same iteration.
- `return dp[target];` answers whether half the total sum is reachable.

## I. Complexity Analysis

- **Time Complexity:** `O(n * target)` = `O(n * sum)` — `n` outer iterations times up to `target = sum / 2` inner updates. (In the worst case `n = 200, target = 10,000`, about `2 × 10^6` simple boolean ops.)
- **Space Complexity:** `O(target)` = `O(sum)` — a single 1D boolean array of size `target + 1` (even bit-packed by `std::vector<bool>` to ~1.25 KB at max constraints!).

## J. Key Learnings

- **Main DSA Concept:** 0/1 Knapsack Subset Sum with 1D space optimization.
- **Key Observation:** Equal partition reduces directly to *"can a subset sum to `total / 2`?"* — and **backward** iteration avoids double-counting the same element.
- **Common Mistakes:**
  - Iterating `j` forwards (`num` to `target`), which mistakenly allows picking the same element multiple times!
  - Forgetting to check `sum % 2 != 0` first (integer division truncates `11 / 2` to `5` and could falsely return `true`!).
- **When to Reuse This Pattern:** Any problem asking whether items can be split/selected once to hit a target sum or balance two groups (e.g., Last Stone Weight II, Target Sum, Ones and Zeroes).
- **Similar Problems:**
  - [Partition to K Equal Sum Subsets](https://leetcode.com/problems/partition-to-k-equal-sum-subsets/) (Medium)
  - [Minimize the Difference Between Target and Chosen Elements](https://leetcode.com/problems/minimize-the-difference-between-target-and-chosen-elements/) (Medium)
  - [Maximum Number of Ways to Partition an Array](https://leetcode.com/problems/maximum-number-of-ways-to-partition-an-array/) (Hard)
  - [Partition Array Into Two Arrays to Minimize Sum Difference](https://leetcode.com/problems/partition-array-into-two-arrays-to-minimize-sum-difference/) (Hard)
