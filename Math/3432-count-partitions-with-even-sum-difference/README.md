# 3432. Count Partitions with Even Sum Difference

## A. Problem Overview

- **Problem #:** 3432
- **Title:** Count Partitions with Even Sum Difference
- **Difficulty:** Easy
- **Topics & Patterns:** Array, Math, Prefix Sum
- **LeetCode URL:** [https://leetcode.com/problems/count-partitions-with-even-sum-difference/](https://leetcode.com/problems/count-partitions-with-even-sum-difference/)
- **C++ Solution:** [3432-count-partitions-with-even-sum-difference.cpp](./3432-count-partitions-with-even-sum-difference.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` of length `n` (`n >= 2`).
- **What to find?** The number of valid split indices `i` (`0 <= i < n - 1`) such that `(sum of left part) - (sum of right part)` is even.
- **Conditions:**
  - Left subarray: `nums[0..i]` (non-empty).
  - Right subarray: `nums[i+1..n-1]` (non-empty).
  - There are `n - 1` possible partition positions in total.
- **Expected output?** An integer count of valid partitions.

## C. Examples

### Example 1

```text
Input: nums = [10,10,3,7,6]
Output: 4
Explanation:
The 4 partitions are:
- [10], [10, 3, 7, 6] with a sum difference of 10 - 26 = -16, which is even.
- [10, 10], [3, 7, 6] with a sum difference of 20 - 16 = 4, which is even.
- [10, 10, 3], [7, 6] with a sum difference of 23 - 13 = 10, which is even.
- [10, 10, 3, 7], [6] with a sum difference of 30 - 6 = 24, which is even.
```

Total sum is `36` (even), so all `5 - 1 = 4` partitions have an even difference.

### Example 2

```text
Input: nums = [1,2,2]
Output: 0
Explanation:
No partition results in an even sum difference.
```

Total sum is `5` (odd). Partitions give `1 - 4 = -3` and `3 - 2 = 1` — both odd.

### Example 3

```text
Input: nums = [2,4,6,8]
Output: 3
Explanation:
All partitions result in an even sum difference.
```

Total sum is `20` (even), so all `4 - 1 = 3` partitions are valid.

### Constraints

- `2 <= n == nums.length <= 100`
- `1 <= nums[i] <= 100`

## D. Brute Force Approach

1. For each split index `i` from `0` to `n - 2`:
   - Compute `leftSum` by summing `nums[0..i]`.
   - Compute `rightSum` by summing `nums[i+1..n-1]`.
   - If `(leftSum - rightSum) % 2 == 0`, increment `count`.
2. Return `count`.

- **Time Complexity:** `O(n^2)`. (A prefix-sum pass lowers this to `O(n)` while still checking every split.)
- **Space Complexity:** `O(1)`.
- **Why optimize?** Simple algebra proves we don't need to evaluate any individual partition at all!

## E. Optimized Approach

- **Main observation (Parity Algebra):**
  Let `L = leftSum`, `R = rightSum`, and `S = L + R` (the total sum of `nums`).
  Then:
  ```text
  L - R = L - (S - L) = 2 * L - S
  ```
  Because `2 * L` is **always even**, the parity (even/odd) of `L - R` depends **solely on `S`**:
  - If `S` is **even**, `L - R` is even for **every** split -> answer is `n - 1`.
  - If `S` is **odd**, `L - R` is odd for **every** split -> answer is `0`.
- **Data structures:** Just one integer accumulator `sum`.
- **Why it works:** Even minus even is even, and even minus odd is odd. The split position `i` cancels out modulo `2`!
- **Beginner intuition:** Think about splitting coins between two jars. Whether the two jars differ by an even or odd amount only depends on whether the *total* number of coins is even or odd — moving one coin between jars changes the difference by `2`, which never flips its parity!

## F. Step-by-Step Dry Run

Trace with **Example 1:** `nums = [10, 10, 3, 7, 6]` (`n = 5`).

| Step | Element `x` | Running `sum` |
| --- | --- | --- |
| init | — | `0` |
| 1 | `10` | `10` |
| 2 | `10` | `20` |
| 3 | `3` | `23` |
| 4 | `7` | `30` |
| 5 | `6` | `36` |

Parity check: `sum % 2 == 0` -> `36 % 2 == 0` (`true`) -> return `nums.size() - 1 = 5 - 1 =` **`4`**.

*(Quick check on Example 2, `[1, 2, 2]`: `sum = 5`, `5 % 2 == 1 != 0` -> return `0`.)*

## G. Visual Explanation

```mermaid
flowchart TD
    A["Compute total sum S of nums"] --> B["Identity: L - R = 2L - S"]
    B --> C{"S % 2 == 0?"}
    C -- Yes --> D["All splits have even diff -> return n - 1"]
    C -- No --> E["No split has even diff -> return 0"]
```

Moving the partition boundary by one element moves `x` from `R` to `L`, changing `L - R` by `+2x` — which is always even and can never change parity.

## H. C++ Solution

```cpp
/*
 * Problem: 3432. Count Partitions with Even Sum Difference
 * Difficulty: Easy
 * Primary Topic: Math
 * Approach: Parity observation: even total sum gives n - 1 valid partitions
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/count-partitions-with-even-sum-difference/
 */

class Solution {
public:
    int countPartitions(vector<int>& nums) {
        int sum = 0;

        for (int x : nums)
            sum += x;

        if (sum % 2 == 0)
            return nums.size() - 1;

        return 0;
    }
};
```

- `for (int x : nums) sum += x;` — computes total sum `S` (max possible value is `100 * 100 = 10,000`, easily fits in `int`).
- `if (sum % 2 == 0) return nums.size() - 1;` — when `S` is even, every non-empty split works.
- `return 0;` — when `S` is odd, zero splits work.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — single linear pass to compute the total sum. (This is the information-theoretic lower bound because every element can flip the parity of the sum.)
- **Space Complexity:** `O(1)` — only uses one integer variable `sum`.

## J. Key Learnings

- **Main DSA concept:** Parity math & algebraic simplification (`mod 2` invariants).
- **Key observation:** `L - R ≡ L + R (mod 2)` — subtraction and addition have identical parity!
- **Common mistakes:**
  - Returning `nums.size()` instead of `nums.size() - 1` (forgetting both subarrays must be non-empty).
  - Building an unnecessary prefix-sum array when total parity decides all partitions simultaneously.
  - Using `sum % 2 == 1` instead of `sum % 2 == 0` when negative numbers could exist (here values are positive, and checking `== 0` is always safe even for negative sums).
- **When to reuse this pattern:** Partition/subarray problems asking about *even/odd* sums, differences, or XOR parity.
- **Similar problems:** Find Pivot Index (LeetCode 724), Partition Equal Subset Sum (LeetCode 416).
