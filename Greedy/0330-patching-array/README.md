## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 330 |
| **Title** | Patching Array |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, Greedy |
| **LeetCode URL** | [Patching Array](https://leetcode.com/problems/patching-array/) |
| **C++ Solution** | [0330-patching-array.cpp](./0330-patching-array.cpp) |

## B. Understand the Problem

- **What is given?** A sorted positive integer array `nums` (ascending order) and a target integer `n`.
- **What to find?** The **minimum number of extra integers ("patches")** you must add to `nums` so that **every** integer in the closed range `[1, n]` can be written as the sum of some subset of elements in the array.
- **Conditions:** Each element in `nums` (or patched value) can be used at most once per sum, and `n` can be as large as `2^(31) - 1`.
- **Expected output:** A single integer giving the minimum number of patches required.

## C. Examples

Official examples from LeetCode:

**Example 1:**

```
Input: nums = [1,3], n = 6
Output: 1
Explanation:
Combinations of nums are [1], [3], [1,3], which form possible sums of: 1, 3, 4.
Now if we add/patch 2 to nums, the combinations are: [1], [2], [3], [1,3], [2,3], [1,2,3].
Possible sums are 1, 2, 3, 4, 5, 6, which now covers the range [1, 6].
So we only need 1 patch.
```

**Example 2:**

```
Input: nums = [1,5,10], n = 20
Output: 2
Explanation: The two patches can be [2, 4].
```

**Example 3:**

```
Input: nums = [1,2,2], n = 5
Output: 0
```

**Constraints:**

- `1 <= nums.length <= 1000`
- `1 <= nums[i] <= 10^(4)`
- `nums` is sorted in ascending order.
- `1 <= n <= 2^(31) - 1`

## D. Brute Force Approach

1. To check whether a set covers `[1, n]`, you would have to enumerate subset sums (or run subset-sum DP up to `n`).
2. Trying candidate patches between `1` and `n` by backtracking or BFS quickly explodes.
3. **Complexity:** Even representing a single DP array of size `n` is impossible because `n` reaches `2^(31) - 1` (~2.14 billion).
4. **Why optimization is needed:** We must track our covered range mathematically as a single interval `[1, miss - 1]` rather than storing individual reachable sums.

## E. Optimized Approach

- **Main observation (contiguous reachable range invariant):** Let `miss` be the **smallest positive integer we cannot yet form** using the numbers processed so far. That means we can currently form **every** integer in `[1, miss - 1]`.
- Now consider the next unused element `nums[i]` (if any):
  - **Case 1: `i < nums.size()` and `nums[i] <= miss`.**
    Adding `nums[i]` lets us shift our covered range `[0, miss - 1]` by `nums[i]`, producing `[nums[i], miss + nums[i] - 1]`. Because `nums[i] <= miss`, there is no gap between `miss - 1` and `nums[i]`, so our combined coverage seamlessly expands to **`[1, miss + nums[i] - 1]`**. Update `miss += nums[i]` and `i++`.
  - **Case 2: `i >= nums.size()` or `nums[i] > miss`.**
    No remaining element in `nums` can help form `miss` (since `nums` is sorted ascending). Therefore we **must patch** some value `<= miss`. The greedy choice that maximizes our new coverage is to patch **`miss` itself**, because it extends `[1, miss - 1]` all the way to **`[1, 2 * miss - 1]`** (doubling the boundary!). Update `miss *= 2` and `patches++`.
- **Stop condition:** Repeat while `miss <= n`. The instant `miss > n`, every integer in `[1, n]` is covered.
- **Why `long long miss` is essential:** When `n = 2^(31) - 1`, `miss` will cross `2^(31) - 1` (either via `miss += nums[i]` or `miss *= 2`), which would overflow a signed 32-bit `int`.
- **Beginner intuition:** It's like designing binary coin denominations (`1, 2, 4, 8, ...`). If you can already pay any amount from `$1` to `$miss - 1`, adding a `$miss` coin instantly lets you pay up to `$2 * miss - 1`. Whenever the array already gives you a coin `<= miss`, grab that free coin first before inventing a new one!

## F. Step-by-Step Dry Run

Tracing **Example 2:** `nums = [1, 5, 10]`, `n = 20`

| Iteration | `miss` | Covered `[1, miss - 1]` | `i` | `nums[i]` | Condition (`i < 3 && nums[i] <= miss`) | Action | `patches` | New `miss` |
| :---: | :---: | :---: | :---: | :---: | :---: | :--- | :---: | :---: |
| Init | `1` | empty | `0` | `1` | — | Start | `0` | `1` |
| 1 | `1` | empty | `0` | `1` | True (`1 <= 1`) | Use `nums[0] = 1`, `i -> 1` | `0` | `2` |
| 2 | `2` | `[1, 1]` | `1` | `5` | False (`5 > 2`) | Patch `2`, double `miss` | `1` | `4` |
| 3 | `4` | `[1, 3]` | `1` | `5` | False (`5 > 4`) | Patch `4`, double `miss` | `2` | `8` |
| 4 | `8` | `[1, 7]` | `1` | `5` | True (`5 <= 8`) | Use `nums[1] = 5`, `i -> 2` | `2` | `13` |
| 5 | `13` | `[1, 12]` | `2` | `10` | True (`10 <= 13`) | Use `nums[2] = 10`, `i -> 3` | `2` | `23` |
| Stop | `23` | `[1, 22]` | `3` | — | `23 > 20` | Exit loop | **`2`** | — |

Patches added: `[2, 4]`, returning **`2`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Init: miss = 1 (long long), i = 0, patches = 0"] --> B{"miss <= n?"}
    B -- "No" --> C["Return patches"]
    B -- "Yes" --> D{"i < nums.size() and nums[i] <= miss?"}
    D -- "Yes" --> E["Use nums[i]: miss += nums[i], i++"]
    D -- "No" --> F["Patch miss: miss *= 2, patches++"]
    E --> B
    F --> B
```

Every iteration either consumes one element from `nums` (increasing `i`) or doubles `miss` (adding one optimal patch), so the algorithm finishes extremely fast even for `n = 2^(31) - 1`.

## H. C++ Solution

```cpp
/*
 * Problem: 330. Patching Array
 * Difficulty: Hard
 * Primary Topic: Greedy
 * Approach: Maintain smallest unreachable sum and greedily patch by doubling
 * Time Complexity: O(m + log n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/patching-array/
 */

class Solution {
public:
    int minPatches(vector<int>& nums, int n) {
        long long miss = 1;
        int i = 0, patches = 0;

        while (miss <= n) {
            if (i < nums.size() && nums[i] <= miss) {
                miss += nums[i];
                i++;
            } else {
                miss *= 2;
                patches++;
            }
        }

        return patches;
    }
};
```

**Line-by-line breakdown:**

- `long long miss = 1;`: Smallest unreachable positive integer. Using 64-bit `long long` prevents overflow when `n` is near `INT_MAX` (`2^(31) - 1`).
- `while (miss <= n)`: Continue until every integer in `[1, n]` is covered.
- `if (i < nums.size() && nums[i] <= miss)`: Reuse the next sorted element if it closes no gap; extend coverage to `[1, miss + nums[i] - 1]`.
- `else { miss *= 2; patches++; }`: Otherwise patch the value `miss` itself, doubling the covered range in a single step.
- `return patches;`: Returns the minimum number of patches needed.

## I. Complexity Analysis

- **Time Complexity: `O(m + log n)`**
  Let `m = nums.size()`. The `if` branch runs at most `m` times (each time incrementing `i`). The `else` branch doubles `miss` each time, so it can run at most `floor(log2(n)) + 1` times (~31 times even when `n = 2^(31) - 1`).
- **Space Complexity: `O(1)`**
  Only three scalar variables (`miss`, `i`, `patches`) are used.

## J. Key Learnings

- **Main DSA concept:** Greedy interval coverage extension / smallest unreachable sum (`miss`).
- **Key observation:** If you can form every sum in `[1, miss - 1]`, adding any value `x <= miss` extends your contiguous range to `[1, miss + x - 1]` with no gaps. When forced to patch, choosing `x = miss` strictly maximizes the expansion.
- **Common mistakes:**
  - Using `int` instead of `long long` for `miss`, causing signed integer overflow when `n = 2^(31) - 1`.
  - Writing `miss < n` instead of `miss <= n` (which fails to cover `n` itself when `miss == n`).
  - Checking `nums[i] < miss` instead of `nums[i] <= miss` (forgetting that `nums[i] == miss` bridges the gap!).
- **When to reuse this pattern:** Subset-sum consecutive coverage problems over sorted coin/weight arrays.
- **Similar problems:**
  - [Maximum Number of Consecutive Values You Can Make](https://leetcode.com/problems/maximum-number-of-consecutive-values-you-can-make/) (Medium)
