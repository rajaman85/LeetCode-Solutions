# 698. Partition to K Equal Sum Subsets

## A. Problem Overview

- **Problem #:** 698
- **Title:** Partition to K Equal Sum Subsets
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Dynamic Programming, Backtracking, Bit Manipulation, Memoization, Bitmask
- **LeetCode URL:** [https://leetcode.com/problems/partition-to-k-equal-sum-subsets/](https://leetcode.com/problems/partition-to-k-equal-sum-subsets/)
- **C++ Solution File:** [0698-partition-to-k-equal-sum-subsets.cpp](./0698-partition-to-k-equal-sum-subsets.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` of positive integers and an integer `k`.
- **What to find?** Return `true` if `nums` can be divided into `k` **non-empty** subsets such that every subset has the **exact same sum**, or `false` otherwise.
- **Conditions:**
  - Every element of `nums` belongs to **exactly one** of the `k` subsets.
  - All `k` subsets must sum to `totalSum / k`.
- **Constraints:**
  - `1 <= k <= nums.length <= 16`
  - `1 <= nums[i] <= 10^(4)`
  - The frequency of each element is in the range `[1, 4]`.
- **Expected output:** `bool` (`true` or `false`).

## C. Examples

### Example 1

```text
Input: nums = [4,3,2,3,5,2,1], k = 4
Output: true
Explanation: It is possible to divide it into 4 subsets (5), (1, 4), (2,3), (2,3) with equal sums.
```

Explanation: Total sum is `20`, so each of the `4` subsets must sum to `20 / 4 = 5`.

### Example 2

```text
Input: nums = [1,2,3,4], k = 3
Output: false
```

Explanation: Total sum is `10`, which is not divisible by `3`, so equal partitioning is impossible.

## D. Brute Force Approach

Try putting every element into any of the `k` buckets (`k^n` assignments) without sorting or pruning, then check whether all buckets have equal sums at the leaves.

- **Time Complexity:** `O(k^n)` — for `n = 16, k = 8`, that's `8^16 ≈ 2.8 x 10^14`.
- **Space Complexity:** `O(n + k)`.
- **Why optimization is needed:** Early feasibility checks, descending ordering, and skipping symmetric empty buckets prune vast regions of impossible assignments immediately.

## E. Optimized Approach

This is the direct generalization of [Matchsticks to Square (#473)](../0473-matchsticks-to-square/README.md) from `4` sides to `k` buckets:

1. **Feasibility checks:**
   - Compute `sum`. If `sum % k != 0`, return `false`.
   - `target = sum / k`.
   - **Sort `nums` descending** so the biggest numbers are placed first and trigger overflow failures near the root.
   - If `nums[0] > target`, return `false` immediately.
2. **Backtrack over `k` buckets:**
   - Maintain `buckets(k, 0)`.
   - For `nums[index]`, try each bucket `i` (`0 .. k - 1`) where `buckets[i] + nums[index] <= target`.
   - Add `nums[index]`, recurse to `index + 1`, and subtract it back if the branch returns `false`.
3. **Zero-bucket symmetry break:**
   - `if (buckets[i] == 0) break;`
   - If placing `nums[index]` into an empty bucket fails, placing it into any subsequent empty bucket is identical — stop the loop immediately.
4. **Base case:** When `index == nums.size()`, every element fit without exceeding `target`, so all `k` buckets must equal `target` — return `true`.

- **Beginner intuition:** Pack the heaviest rocks into `k` identical crates first. Once a rock fails inside an empty crate, there's zero point trying it in any other empty crate.
- **Note on stronger alternatives:** On tricky adversarial tests, adding duplicate-bucket-sum skipping (`seen` set or checking `buckets[i] == buckets[j]`), searching **one subset at a time**, or using **bitmask DP** (`O(n * 2^n)` time, `O(2^n)` space) provides much tighter worst-case runtime than `O(k^n)`.

## F. Step-by-Step Dry Run

Tracing **Example 1**: `nums = [4, 3, 2, 3, 5, 2, 1]`, `k = 4`.
- `sum = 20`, `20 % 4 == 0`, `target = 5`.
- Sorted descending: `[5, 4, 3, 3, 2, 2, 1]`. `nums[0] = 5 <= 5` (OK).

| Step | `index` | `nums[index]` | Bucket Chosen | Check (`<= 5`) | `buckets` After |
| ---: | :---: | :---: | :---: | :---: | :--- |
| 1 | 0 | `5` | `0` | `0 + 5 <= 5` | `[5, 0, 0, 0]` |
| 2 | 1 | `4` | `1` (`0` full) | `0 + 4 <= 5` | `[5, 4, 0, 0]` |
| 3 | 2 | `3` | `2` (`0,1` exceed) | `0 + 3 <= 5` | `[5, 4, 3, 0]` |
| 4 | 3 | `3` | `3` (`0,1,2` exceed) | `0 + 3 <= 5` | `[5, 4, 3, 3]` |
| 5 | 4 | `2` | `2` (`0,1` exceed) | `3 + 2 <= 5` | `[5, 4, 5, 3]` |
| 6 | 5 | `2` | `3` (`0,1,2` exceed) | `3 + 2 <= 5` | `[5, 4, 5, 5]` |
| 7 | 6 | `1` | `1` (`0` full) | `4 + 1 <= 5` | `[5, 5, 5, 5]` |
| 8 | 7 | — | Base case | `index == 7` | **Return `true`!** |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Compute sum; sum % k == 0?"] -->|"No"| F["return false"]
    A -->|"Yes"| B["target = sum / k; sort nums descending"]
    B --> C{"nums[0] > target?"}
    C -->|"Yes"| F
    C -->|"No"| D["solve(index=0, buckets=[0..0])"]
    D --> E{"index == n?"}
    E -->|"Yes"| T["return true"]
    E -->|"No"| G["For bucket i = 0..k-1"]
    G --> H{"buckets[i] + nums[index] <= target?"}
    H -->|"Yes"| I["Add to bucket i, recurse index + 1"]
    I -->|"true"| T
    I -->|"false"| J["Remove from bucket i"]
    H -->|"No"| K{"buckets[i] == 0?"}
    J --> K
    K -->|"Yes"| L["break (empty buckets identical)"]
    K -->|"No"| G
```

Every recursive call assigns the largest remaining element to a valid bucket, skipping identical empty buckets on backtrack.

## H. C++ Solution

```cpp
/*
 * Problem: 698. Partition to K Equal Sum Subsets
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Sort descending and backtrack filling k equal-sum buckets
 * Time Complexity: O(k^n)
 * Space Complexity: O(n + k)
 * Link: https://leetcode.com/problems/partition-to-k-equal-sum-subsets/
 */

class Solution {
public:
    bool solve(vector<int>& nums, vector<int>& buckets, int index, int target) {
        if (index == nums.size())
            return true;

        for (int i = 0; i < buckets.size(); i++) {
            if (buckets[i] + nums[index] <= target) {
                buckets[i] += nums[index];

                if (solve(nums, buckets, index + 1, target))
                    return true;

                buckets[i] -= nums[index];
            }

            if (buckets[i] == 0)
                break;
        }

        return false;
    }

    bool canPartitionKSubsets(vector<int>& nums, int k) {
        int sum = 0;

        for (int x : nums)
            sum += x;

        if (sum % k != 0)
            return false;

        int target = sum / k;

        sort(nums.rbegin(), nums.rend());

        if (nums[0] > target)
            return false;

        vector<int> buckets(k, 0);

        return solve(nums, buckets, 0, target);
    }
};
```

### Code Breakdown

- **Pre-checks:** `sum % k != 0` and `nums[0] > target` catch impossible inputs in `O(n log n)` before entering DFS.
- **`buckets(k, 0)`:** Tracks the running sum inside each of the `k` subsets.
- **`if (buckets[i] == 0) break;`:** Eliminates symmetric exploration across empty buckets.
- **Note on non-empty guarantee:** Because `nums[i] >= 1` and every bucket ends at `target = sum / k >= 1`, no bucket can remain empty at the base case.

## I. Complexity Analysis

- **Time Complexity:** `O(k^n)` worst case (since `k <= n <= 16`).
  - Each of the `n` items tries up to `k` buckets; sorting descending and zero-bucket pruning drastically speed up typical cases. (Note: without skipping equal non-zero bucket values or switching to bitmask DP `O(n * 2^n)`, adversarial inputs can approach exponential worst-case runtime.)
- **Space Complexity:** `O(n + k)` auxiliary space.
  - Recursion depth is `n` and `buckets` stores `k` integers.

## J. Key Learnings

- **Main DSA concept:** K-way equal-sum partition backtracking.
- **Key observation:** Matchsticks to Square (#473) is literally this exact problem with `k = 4` — recognizing the underlying bucket-packing template solves both!
- **Common mistakes:**
  - Sorting ascending instead of descending (massive slowdown).
  - Forgetting `if (buckets[i] == 0) break;` (explores `k!` identical empty bucket orderings).
  - Forgetting `sum % k != 0` check (integer division silently truncates!).
- **When to reuse this pattern:** Fair distribution of cookies, minimum time to finish jobs, or any small-`n` equal/balanced bucket partition.
- **Similar problems:**
  - [Partition Equal Subset Sum](https://leetcode.com/problems/partition-equal-subset-sum/) (Medium)
  - [Fair Distribution of Cookies](https://leetcode.com/problems/fair-distribution-of-cookies/) (Medium)
  - [Maximum Number of Ways to Partition an Array](https://leetcode.com/problems/maximum-number-of-ways-to-partition-an-array/) (Hard)
  - [Maximum Rows Covered by Columns](https://leetcode.com/problems/maximum-rows-covered-by-columns/) (Medium)
