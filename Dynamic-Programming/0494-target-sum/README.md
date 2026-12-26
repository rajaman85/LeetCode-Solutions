# 494. Target Sum

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 494 |
| **Title** | Target Sum |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Dynamic Programming (0/1 Knapsack / Subset Sum Count), Math Reduction |
| **LeetCode URL** | [https://leetcode.com/problems/target-sum/](https://leetcode.com/problems/target-sum/) |
| **C++ Solution** | [0494-target-sum.cpp](./0494-target-sum.cpp) |

## B. Understand the Problem

- **What is given?** An integer array `nums` of non-negative integers and an integer `target`.
- **What do we need to find?** The **number of different ways** to place either `+` or `-` in front of every element in `nums` so the resulting expression evaluates to `target`.
- **Constraints & rules:**
  - Every element in `nums` must get exactly one symbol (`+` or `-`).
  - `1 <= nums.length <= 20`
  - `0 <= nums[i] <= 1000`
  - `0 <= sum(nums[i]) <= 1000`
  - `-1000 <= target <= 1000`
- **Expected output:** A single integer — total count of valid sign assignments.

## C. Examples

### Example 1

```text
Input: nums = [1,1,1,1,1], target = 3
Output: 5
Explanation: There are 5 ways to assign symbols to make the sum of nums be target 3.
-1 + 1 + 1 + 1 + 1 = 3
+1 - 1 + 1 + 1 + 1 = 3
+1 + 1 - 1 + 1 + 1 = 3
+1 + 1 + 1 - 1 + 1 = 3
+1 + 1 + 1 + 1 - 1 = 3
```

### Example 2

```text
Input: nums = [1], target = 1
Output: 1
```

**Watch out for zeroes!** Since `0 <= nums[i] <= 1000`, an element equal to `0` still gives **two** distinct expressions (`+0` and `-0`) that both count!

## D. Brute Force Approach

Try both `+nums[i]` and `-nums[i]` recursively for every index `i`, counting how many leaves end with sum equal to `target`.

- **Time Complexity:** `O(2^n)` — two branches per element. (With `n <= 20`, `2^20 ≈ 10^6` actually barely passes, though DP is dramatically faster and scales further.)
- **Space Complexity:** `O(n)` — recursion depth.
- **Why optimize?** Using algebra, we can eliminate negative sums entirely and solve it cleanly as a small 1D counting knapsack!

## E. Optimized Approach

### Main Observation (Algebraic Reduction to Subset Sum Count)

Split `nums` into two disjoint subsets based on the sign placed in front of them:
- `P` = elements given a `+` sign
- `N` = elements given a `-` sign

We know two equations:

```text
sum(P) - sum(N) = target
sum(P) + sum(N) = sum        (total sum of nums)
```

Add the two equations together:

```text
2 * sum(P) = sum + target
sum(P)     = (sum + target) / 2
```

So the entire problem reduces to: **how many subsets `P` of `nums` sum to `s = (sum + target) / 2`?**

### Necessary Feasibility Checks

1. If `abs(target) > sum`, it is impossible (even putting all `+` or all `-` can't reach `target`) → return `0`.
2. If `(sum + target) % 2 != 0`, `s` is not an integer → return `0`.
   *(Because check 1 guarantees `abs(target) <= sum`, `sum + target >= 0`, so both `s >= 0` and `% 2` are completely safe!)*

### 1D 0/1 Knapsack Counting DP

Define `dp[j]` = number of subsets of the elements processed so far that sum to `j`.

- Base case: `dp[0] = 1` (one way to make sum `0`: pick nothing).
- Transition: For each `num` in `nums`, iterate `j` **backwards** from `s` down to `num`:

```text
dp[j] += dp[j - num]
```

### Why Does `num == 0` Work Automatically?

When `num == 0`, the loop hits `dp[j] += dp[j - 0]`, which **doubles** every `dp[j]` once — accurately reflecting that every `0` can take either `+` or `-`! For example, `nums = [0], target = 0` gives `s = 0`, `dp[0] = 1`, then `dp[0] += dp[0]` → `2` (`+0` and `-0`).

### Beginner Intuition

Instead of tracking positive and negative totals simultaneously, notice that choosing which numbers get a `+` automatically forces the rest to get a `-`. One quick line of algebra turns a tricky sign problem into the familiar subset-sum counting problem.

## F. Step-by-Step Dry Run

Trace on **Example 1**: `nums = [1, 1, 1, 1, 1]`, `target = 3`.

- `sum = 5`
- Check: `abs(3) <= 5` (ok), `(5 + 3) % 2 == 0` (ok)
- Target subset sum: `s = (5 + 3) / 2 = 4`
- Init: `dp = [1, 0, 0, 0, 0]` (indices `0..4`)

| Step | `num` | `dp[0]` | `dp[1]` | `dp[2]` | `dp[3]` | `dp[4]` | Update rule (`j = 4 → 1`) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| Init | — | `1` | `0` | `0` | `0` | `0` | Base case |
| 1 | `1` | `1` | `1` | `0` | `0` | `0` | `dp[1] += dp[0]` |
| 2 | `1` | `1` | `2` | `1` | `0` | `0` | `dp[2]+=dp[1], dp[1]+=dp[0]` |
| 3 | `1` | `1` | `3` | `3` | `1` | `0` | Pascal row 3 |
| 4 | `1` | `1` | `4` | `6` | `4` | `1` | Pascal row 4 |
| 5 | `1` | `1` | `5` | `10` | `10` | **`5`** | Pascal row 5 |

Final return value: `dp[4] = 5`. (Notice `C(5, 4) = 5` ways to choose 4 elements for `+`!)

## G. Visual Explanation

```mermaid
flowchart TD
    In["sum = accumulate(nums)"] --> Check1{"abs(target) > sum?"}
    Check1 -->|"Yes"| Zero1["Return 0"]
    Check1 -->|"No"| Check2{"(sum + target) % 2 != 0?"}
    Check2 -->|"Yes"| Zero2["Return 0"]
    Check2 -->|"No"| Reduce["s = (sum + target) / 2"]
    Reduce --> Init["dp[0] = 1, dp[1..s] = 0"]
    Init --> Outer["For each num in nums"]
    Outer --> Inner["For j = s DOWN TO num: dp[j] += dp[j - num]"]
    Inner --> Done["Return dp[s]"]
```

A quick algebraic transformation eliminates all negative indices and turns the sign-assignment problem into a clean 1D counting knapsack.

## H. C++ Solution

```cpp
/*
 * Problem: 494. Target Sum
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Reduce to subset-sum count solved via 1D 0/1 knapsack DP
 * Time Complexity: O(n * sum)
 * Space Complexity: O(sum)
 * Link: https://leetcode.com/problems/target-sum/
 */

class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int sum = accumulate(nums.begin(), nums.end(), 0);

        if (abs(target) > sum) return 0;
        if ((sum + target) % 2 != 0) return 0;

        int s = (sum + target) / 2;

        vector<int> dp(s + 1, 0);
        dp[0] = 1;

        for (int num : nums) {
            for (int j = s; j >= num; j--) {
                dp[j] += dp[j - num];
            }
        }

        return dp[s];
    }
};
```

### Code Breakdown

- `accumulate(nums.begin(), nums.end(), 0)` computes total `sum`.
- `if (abs(target) > sum) return 0;` guarantees `s` is non-negative and reachable in magnitude.
- `if ((sum + target) % 2 != 0) return 0;` guarantees `(sum + target)` divides evenly by `2`.
- `vector<int> dp(s + 1, 0); dp[0] = 1;` initializes the subset-sum count array.
- `for (int j = s; j >= num; j--) dp[j] += dp[j - num];` iterates backward so each element is counted once — and when `num == 0`, it cleanly doubles every `dp[j]` (counting `+0` and `-0`).

## I. Complexity Analysis

- **Time Complexity:** `O(n * s)` = `O(n * sum)` — `n` outer iterations times `s + 1` inner iterations (at most `20 × 1000 = 20,000` operations under constraints).
- **Space Complexity:** `O(s)` = `O(sum)` — a single 1D array of size `s + 1`.

## J. Key Learnings

- **Main DSA Concept:** 0/1 Knapsack **counting** DP combined with algebraic reduction.
- **Key Observation:** `P - N = target` and `P + N = sum` implies `P = (sum + target) / 2`, turning sign assignment into non-negative subset-sum counting.
- **Common Mistakes:**
  - Forgetting `if (abs(target) > sum) return 0;` (can produce a **negative** `s` when `target < -sum`, crashing `vector<int> dp(s + 1)`!).
  - Skipping `num == 0` with `if (num == 0) continue;` (wrong! Every zero doubles the valid expression count because `+0` and `-0` both count).
  - Iterating `j` forwards instead of backwards (reuses elements multiple times).
- **When to Reuse This Pattern:** Anytime elements can be partitioned into `+` and `-` groups to hit a target difference (e.g., Partition Equal Subset Sum, Last Stone Weight II).
- **Similar Problems:**
  - [Expression Add Operators](https://leetcode.com/problems/expression-add-operators/) (Hard)
  - [Ways to Express an Integer as Sum of Powers](https://leetcode.com/problems/ways-to-express-an-integer-as-sum-of-powers/) (Medium)
